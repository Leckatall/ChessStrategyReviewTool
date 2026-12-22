/**
 * @file
 * Tests for application::SessionRepertoire. Each case builds the owner on a
 * test::FakeRepertoireRepository.
 */

#include <QtTest/QtTest>

#include "notation/colour.h"
#include "repertoire/position_graph.h"
#include "repertoire/repertoire.h"
#include "session/session_repertoire.h"
#include "support/fake_repertoire_repository.h"
#include "support/owner_snapshot.h"
#include "support/repertoires.h"
#include "support/working_copies.h"

using csrt::application::RepertoireError;
using csrt::application::Revision;
using csrt::application::SessionRepertoire;
using csrt::domain::Colour;
using csrt::domain::PositionGraph;
using csrt::domain::Repertoire;
using csrt::test::FakeRepertoireRepository;

namespace {
    /** Returns the paths @p fake has saved to, oldest first, as a list Qt Test can print. */
    QStringList savesOf(const FakeRepertoireRepository &fake) {
        return {fake.saves.begin(), fake.saves.end()};
    }
} // namespace

namespace csrt::test {
    /**
     * Tests of application::SessionRepertoire: the working copy it holds, the writes it makes
     * through a FakeRepertoireRepository, and the changed() signal it emits.
     */
    class TestSessionRepertoire : public QObject {
        Q_OBJECT
    private slots:
        void startsClosed();
        void fixturesDiffer();
        void installRecordsFinalState();
        void closeReleasesOnce();
        void changedCandidateSaved();
        void changedCandidateFailedWrite();
        void failedWriteOfSavedContentsStaysUnsaved();
        void nextCandidateRecovers();
        void createWritesThenInstalls_data();
        void createWritesThenInstalls();
        void createFailureChangesNothing();
        void saveAsToOtherPath();
        void saveAsToActivePath();
        void saveAsFailureChangesNothing();
        void equalCandidateDoesNothing_data();
        void equalCandidateDoesNothing();
    };

    /**
     * A new owner holds no working copy: it is not open, has no repertoire, no active path, is
     * not unsaved and has revision 0.
     */
    void TestSessionRepertoire::startsClosed() {
        FakeRepertoireRepository fake;
        const SessionRepertoire owner(fake);

        QVERIFY(!owner.isOpen());
        QVERIFY(!owner.repertoire().has_value());
        QVERIFY(owner.activePath().isEmpty());
        QVERIFY(!owner.isUnsaved());
        QCOMPARE(owner.revision(), Revision{0});
    }

    /**
     * The shared repertoires differ pairwise, and `populatedRepertoire()` holds six positions,
     * the transposition counted once, with a snapshot on the root.
     */
    void TestSessionRepertoire::fixturesDiffer() {
        const Repertoire populated = populatedRepertoire(Colour::White);
        const Repertoire changed = changedRepertoire(Colour::White);
        const Repertoire changedAgain = changedAgainRepertoire(Colour::White);

        QVERIFY(populated != changed);
        QVERIFY(populated != changedAgain);
        QVERIFY(changed != changedAgain);
        QCOMPARE(populated.graph.positions().size(), 6u);
        const PositionGraph::Node *root = populated.graph.node(populated.graph.root());
        QVERIFY(root != nullptr);
        QVERIFY(root->explorer.has_value());
    }

    /**
     * `install()` opens the repertoire at its path, not unsaved, without writing, and emits
     * `SessionRepertoire::changed()` once with that final state and a new revision.
     */
    void TestSessionRepertoire::installRecordsFinalState() {
        FakeRepertoireRepository fake;
        SessionRepertoire owner(fake);
        OwnerRecorder recorder(owner, fake);

        owner.install(populatedRepertoire(Colour::Black), QStringLiteral("a.csrt"));

        QCOMPARE(recorder.snapshots.size(), 1);
        const OwnerSnapshot &installed = recorder.snapshots.front();
        QVERIFY(installed.open);
        QVERIFY(installed.repertoire == populatedRepertoire(Colour::Black));
        QCOMPARE(installed.path, QStringLiteral("a.csrt"));
        QVERIFY(!installed.unsaved);
        QVERIFY(installed.revision != Revision{0});
        QCOMPARE(installed.saves, 0u);
        QVERIFY(snapshotOf(owner, fake) == installed);
    }

    /**
     * `close()` on an open owner releases the working copy and emits
     * `SessionRepertoire::changed()` once with a new revision; a second `close()` emits nothing
     * and changes nothing. Each call is checked as soon as it returns.
     */
    void TestSessionRepertoire::closeReleasesOnce() {
        FakeRepertoireRepository fake;
        SessionRepertoire owner(fake);
        openClean(fake, owner, QStringLiteral("a.csrt"));
        const Revision openRevision = owner.revision();
        OwnerRecorder recorder(owner, fake);

        owner.close();

        QCOMPARE(recorder.snapshots.size(), 1);
        const OwnerSnapshot closed = recorder.snapshots.front();
        QVERIFY(!closed.open);
        QVERIFY(!closed.repertoire.has_value());
        QVERIFY(closed.path.isEmpty());
        QVERIFY(!closed.unsaved);
        QVERIFY(closed.revision != openRevision);
        QCOMPARE(closed.saves, 0u);
        QVERIFY(snapshotOf(owner, fake) == closed);

        owner.close();

        QCOMPARE(recorder.snapshots.size(), 1);
        QVERIFY(snapshotOf(owner, fake) == closed);
    }

    /**
     * A changed candidate on a clean working copy is written to the active path, then becomes
     * the working copy, not unsaved, announced once with a new revision.
     */
    void TestSessionRepertoire::changedCandidateSaved() {
        FakeRepertoireRepository fake;
        SessionRepertoire owner(fake);
        openClean(fake, owner, QStringLiteral("a.csrt"));
        const Revision before = owner.revision();
        OwnerRecorder recorder(owner, fake);

        const auto result = owner.submit(changedRepertoire(Colour::White));

        QVERIFY(result.has_value());
        QCOMPARE(savesOf(fake), QStringList{QStringLiteral("a.csrt")});
        const application::LoadedRepertoire &file = fake.files.at(QStringLiteral("a.csrt"));
        QVERIFY(file.repertoire == changedRepertoire(Colour::White));
        QVERIFY(!file.newerFormat);
        QCOMPARE(recorder.snapshots.size(), 1);
        const OwnerSnapshot &saved = recorder.snapshots.front();
        QVERIFY(saved.repertoire == changedRepertoire(Colour::White));
        QVERIFY(!saved.unsaved);
        QVERIFY(saved.revision != before);
        QCOMPARE(saved.saves, 1u);
    }

    /**
     * A changed candidate whose write fails returns the write's error and still becomes the
     * working copy, marked unsaved and announced once, while the file keeps its contents.
     */
    void TestSessionRepertoire::changedCandidateFailedWrite() {
        FakeRepertoireRepository fake;
        SessionRepertoire owner(fake);
        openClean(fake, owner, QStringLiteral("a.csrt"));
        fake.unwritable.insert(QStringLiteral("a.csrt"));
        const Revision before = owner.revision();
        OwnerRecorder recorder(owner, fake);

        const auto result = owner.submit(changedRepertoire(Colour::White));

        QVERIFY(!result.has_value());
        QCOMPARE(result.error().kind, RepertoireError::Kind::Unwritable);
        QCOMPARE(result.error().detail, QStringLiteral("disk full"));
        QVERIFY(
            fake.files.at(QStringLiteral("a.csrt")).repertoire ==
            populatedRepertoire(Colour::White));
        QCOMPARE(recorder.snapshots.size(), 1);
        const OwnerSnapshot &kept = recorder.snapshots.front();
        QVERIFY(kept.repertoire == changedRepertoire(Colour::White));
        QVERIFY(kept.unsaved);
        QVERIFY(kept.revision != before);
    }

    /**
     * After a failed write, a candidate equal to the saved file whose write also fails becomes
     * the working copy and stays unsaved: the flag follows writes, not contents.
     */
    void TestSessionRepertoire::failedWriteOfSavedContentsStaysUnsaved() {
        FakeRepertoireRepository fake;
        SessionRepertoire owner(fake);
        openClean(fake, owner, QStringLiteral("a.csrt"));
        fake.unwritable.insert(QStringLiteral("a.csrt"));
        OwnerRecorder recorder(owner, fake);
        static_cast<void>(owner.submit(changedRepertoire(Colour::White)));
        const OwnerSnapshot previous = snapshotOf(owner, fake);
        recorder.clear();

        const auto result = owner.submit(populatedRepertoire(Colour::White));

        QVERIFY(!result.has_value());
        QVERIFY(previous.unsaved);
        QVERIFY(previous.repertoire == changedRepertoire(Colour::White));
        QCOMPARE(result.error().kind, RepertoireError::Kind::Unwritable);
        QCOMPARE(recorder.snapshots.size(), 1);
        const OwnerSnapshot &kept = recorder.snapshots.front();
        QVERIFY(kept.repertoire == populatedRepertoire(Colour::White));
        QVERIFY(kept.unsaved);
        QVERIFY(kept.revision != previous.revision);
    }

    /**
     * After a failed write, the next changed candidate is written in full to the active path,
     * and its successful write clears the unsaved flag.
     */
    void TestSessionRepertoire::nextCandidateRecovers() {
        FakeRepertoireRepository fake;
        SessionRepertoire owner(fake);
        openClean(fake, owner, QStringLiteral("a.csrt"));
        fake.unwritable.insert(QStringLiteral("a.csrt"));
        OwnerRecorder recorder(owner, fake);
        static_cast<void>(owner.submit(changedRepertoire(Colour::White)));
        fake.unwritable.erase(QStringLiteral("a.csrt"));
        fake.clearLogs();
        const OwnerSnapshot previous = snapshotOf(owner, fake);
        recorder.clear();

        const auto result = owner.submit(changedAgainRepertoire(Colour::White));

        QVERIFY(previous.unsaved);
        QVERIFY(previous.repertoire == changedRepertoire(Colour::White));
        QVERIFY(result.has_value());
        QCOMPARE(savesOf(fake), QStringList{QStringLiteral("a.csrt")});
        QVERIFY(
            fake.files.at(QStringLiteral("a.csrt")).repertoire ==
            changedAgainRepertoire(Colour::White));
        QCOMPARE(recorder.snapshots.size(), 1);
        const OwnerSnapshot &recovered = recorder.snapshots.front();
        QVERIFY(recovered.repertoire == changedAgainRepertoire(Colour::White));
        QCOMPARE(recovered.path, QStringLiteral("a.csrt"));
        QVERIFY(!recovered.unsaved);
        QCOMPARE(recovered.saves, 1u);
        QVERIFY(recovered.revision != previous.revision);
    }

    /** Each colour a new repertoire can have. */
    void TestSessionRepertoire::createWritesThenInstalls_data() {
        QTest::addColumn<Colour>("colour");

        QTest::newRow("White") << Colour::White;
        QTest::newRow("Black") << Colour::Black;
    }

    /**
     * `create()` on a closed owner writes an empty repertoire of the row's colour to the path,
     * then installs it there, not unsaved, announced once.
     */
    void TestSessionRepertoire::createWritesThenInstalls() {
        QFETCH(Colour, colour);
        const Repertoire empty{colour, PositionGraph{}};
        FakeRepertoireRepository fake;
        SessionRepertoire owner(fake);
        OwnerRecorder recorder(owner, fake);

        const auto result = owner.create(empty, QStringLiteral("new.csrt"));

        QVERIFY(result.has_value());
        QCOMPARE(savesOf(fake), QStringList{QStringLiteral("new.csrt")});
        const auto loaded = fake.load(QStringLiteral("new.csrt"));
        QVERIFY(loaded.has_value());
        QVERIFY(loaded->repertoire == empty);
        QVERIFY(!loaded->newerFormat);
        QCOMPARE(recorder.snapshots.size(), 1);
        const OwnerSnapshot &created = recorder.snapshots.front();
        QVERIFY(created.open);
        QVERIFY(created.repertoire == empty);
        QCOMPARE(created.path, QStringLiteral("new.csrt"));
        QVERIFY(!created.unsaved);
        QCOMPARE(created.saves, 1u);
        QVERIFY(created.revision != Revision{0});
    }

    /**
     * A `create()` whose write fails returns the error and leaves the unsaved working copy, its
     * path, flag and revision as they were, with nothing announced and no file made.
     */
    void TestSessionRepertoire::createFailureChangesNothing() {
        FakeRepertoireRepository fake;
        SessionRepertoire owner(fake);
        openUnsaved(fake, owner, QStringLiteral("a.csrt"));
        fake.unwritable.insert(QStringLiteral("new.csrt"));
        const OwnerSnapshot before = snapshotOf(owner, fake);
        OwnerRecorder recorder(owner, fake);

        const auto result =
            owner.create(Repertoire{Colour::Black, PositionGraph{}}, QStringLiteral("new.csrt"));

        QVERIFY(!result.has_value());
        QCOMPARE(result.error().kind, RepertoireError::Kind::Unwritable);
        QCOMPARE(result.error().detail, QStringLiteral("disk full"));
        QVERIFY(recorder.snapshots.isEmpty());
        OwnerSnapshot expected = before;
        expected.saves += 1;
        QVERIFY(snapshotOf(owner, fake) == expected);
        QCOMPARE(fake.files.count(QStringLiteral("new.csrt")), 0u);
    }

    /**
     * `saveAs()` to another path writes the unsaved working copy there and adopts that path, not
     * unsaved, announced once, leaving the previous file as it was.
     */
    void TestSessionRepertoire::saveAsToOtherPath() {
        FakeRepertoireRepository fake;
        SessionRepertoire owner(fake);
        openUnsaved(fake, owner, QStringLiteral("a.csrt"));
        const Revision before = owner.revision();
        OwnerRecorder recorder(owner, fake);

        const auto result = owner.saveAs(QStringLiteral("b.csrt"));

        QVERIFY(result.has_value());
        QCOMPARE(savesOf(fake), QStringList{QStringLiteral("b.csrt")});
        const auto loaded = fake.load(QStringLiteral("b.csrt"));
        QVERIFY(loaded.has_value());
        QVERIFY(loaded->repertoire == changedRepertoire(Colour::White));
        QVERIFY(
            fake.files.at(QStringLiteral("a.csrt")).repertoire ==
            populatedRepertoire(Colour::White));
        QCOMPARE(recorder.snapshots.size(), 1);
        const OwnerSnapshot &copied = recorder.snapshots.front();
        QCOMPARE(copied.path, QStringLiteral("b.csrt"));
        QVERIFY(!copied.unsaved);
        QVERIFY(copied.revision != before);
        QCOMPARE(copied.saves, 1u);
    }

    /**
     * `saveAs()` to the active path replaces that file with the unsaved working copy and clears
     * the unsaved flag, announced once.
     */
    void TestSessionRepertoire::saveAsToActivePath() {
        FakeRepertoireRepository fake;
        SessionRepertoire owner(fake);
        openUnsaved(fake, owner, QStringLiteral("a.csrt"));
        const Revision before = owner.revision();
        OwnerRecorder recorder(owner, fake);

        const auto result = owner.saveAs(QStringLiteral("a.csrt"));

        QVERIFY(result.has_value());
        QCOMPARE(savesOf(fake), QStringList{QStringLiteral("a.csrt")});
        QVERIFY(
            fake.files.at(QStringLiteral("a.csrt")).repertoire == changedRepertoire(Colour::White));
        QCOMPARE(recorder.snapshots.size(), 1);
        const OwnerSnapshot &replaced = recorder.snapshots.front();
        QCOMPARE(replaced.path, QStringLiteral("a.csrt"));
        QVERIFY(!replaced.unsaved);
        QCOMPARE(replaced.saves, 1u);
        QVERIFY(replaced.revision != before);
    }

    /**
     * A `saveAs()` whose write fails returns the error and leaves the unsaved working copy, its
     * path, flag and revision as they were, with nothing announced.
     */
    void TestSessionRepertoire::saveAsFailureChangesNothing() {
        FakeRepertoireRepository fake;
        SessionRepertoire owner(fake);
        openUnsaved(fake, owner, QStringLiteral("a.csrt"));
        fake.unwritable.insert(QStringLiteral("b.csrt"));
        const OwnerSnapshot before = snapshotOf(owner, fake);
        OwnerRecorder recorder(owner, fake);

        const auto result = owner.saveAs(QStringLiteral("b.csrt"));

        QVERIFY(!result.has_value());
        QCOMPARE(result.error().kind, RepertoireError::Kind::Unwritable);
        QVERIFY(recorder.snapshots.isEmpty());
        OwnerSnapshot expected = before;
        expected.saves += 1;
        QVERIFY(snapshotOf(owner, fake) == expected);
    }

    /** A clean working copy, from openClean(), and an unsaved one, from openUnsaved(). */
    void TestSessionRepertoire::equalCandidateDoesNothing_data() {
        QTest::addColumn<bool>("unsaved");

        QTest::newRow("clean") << false;
        QTest::newRow("unsaved") << true;
    }

    /**
     * A candidate equal to the working copy, whether the working copy itself or a separate copy
     * of it, succeeds with no write, no announcement and no change to the owner's state; an
     * unsaved copy stays unsaved.
     */
    void TestSessionRepertoire::equalCandidateDoesNothing() {
        QFETCH(bool, unsaved);
        FakeRepertoireRepository fake;
        SessionRepertoire owner(fake);
        if (unsaved) {
            openUnsaved(fake, owner, QStringLiteral("a.csrt"));
        } else {
            openClean(fake, owner, QStringLiteral("a.csrt"));
        }
        QVERIFY(owner.repertoire().has_value());
        const Repertoire separateCopy = *owner.repertoire();
        const OwnerSnapshot before = snapshotOf(owner, fake);
        OwnerRecorder recorder(owner, fake);

        const auto sameObject = owner.submit(*owner.repertoire());

        QVERIFY(sameObject.has_value());
        QVERIFY(fake.saves.empty());
        QVERIFY(recorder.snapshots.isEmpty());
        QVERIFY(snapshotOf(owner, fake) == before);
        QCOMPARE(owner.isUnsaved(), unsaved);

        const auto equalValue = owner.submit(separateCopy);

        QVERIFY(equalValue.has_value());
        QVERIFY(fake.saves.empty());
        QVERIFY(recorder.snapshots.isEmpty());
        QVERIFY(snapshotOf(owner, fake) == before);
        QCOMPARE(owner.isUnsaved(), unsaved);
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestSessionRepertoire)
#include "test_session_repertoire.moc"
