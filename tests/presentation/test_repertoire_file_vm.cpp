/**
 * @file
 * Tests for presentation::RepertoireFileViewModel. Each case builds a Fixture: the view model on
 * a real application::ManageRepertoireFile, application::Session and
 * application::SessionRepertoire, writing through a test::FakeRepertoireRepository.
 */

#include <optional>
#include <QList>
#include <QObject>
#include <QSignalSpy>
#include <QString>
#include <QStringList>
#include <QTest>

#include "notation/colour.h"
#include "ports/repertoire_repository.h"
#include "repertoire/position_graph.h"
#include "repertoire/repertoire.h"
#include "repertoire/repertoire_file_vm.h"
#include "session/session.h"
#include "session/session_repertoire.h"
#include "support/fake_repertoire_repository.h"
#include "support/owner_snapshot.h"
#include "support/repertoires.h"
#include "support/working_copies.h"
#include "usecases/manage_repertoire_file.h"

using csrt::application::LoadedRepertoire;
using csrt::application::ManageRepertoireFile;
using csrt::application::RepertoireError;
using csrt::application::Session;
using csrt::application::SessionRepertoire;
using csrt::domain::Colour;
using csrt::domain::PositionGraph;
using csrt::domain::Repertoire;
using csrt::presentation::CommandOutcome;
using csrt::presentation::RepertoireFileViewModel;
using csrt::test::FakeRepertoireRepository;
using csrt::test::openClean;
using csrt::test::populatedRepertoire;

namespace {
    /**
     * The objects a case works with, each declared after the ones it uses so that it is
     * destroyed first.
     */
    struct Fixture {
        /// The repository the owner and the use case read and write through.
        FakeRepertoireRepository fake;
        /// The board the use case resets after New and Open.
        Session session;
        /// The owner of the working copy, writing through #fake.
        SessionRepertoire owner{fake};
        /// The use case the view model forwards its commands to.
        ManageRepertoireFile files{owner, session, fake};
        /// The view model under test.
        RepertoireFileViewModel vm{files};
    };

    /** Returns the window title for a repertoire open at `a.csrt`, in any folder. */
    QString aTitle() {
        return QStringLiteral("a.csrt[*] — Chess Strategy Review Tool");
    }

    /** Returns the window title for a repertoire open at `b.csrt`, in any folder. */
    QString bTitle() {
        return QStringLiteral("b.csrt[*] — Chess Strategy Review Tool");
    }

    /** Returns the window title while no repertoire is open. */
    QString plainTitle() {
        return QStringLiteral("Chess Strategy Review Tool");
    }

    /** Returns the name of @p outcome's kind, as text Qt Test can print. */
    QString kindOf(const CommandOutcome &outcome) {
        switch (outcome.kind) {
        case CommandOutcome::Kind::Done:
            return QStringLiteral("Done");
        case CommandOutcome::Kind::NeedsConfirmation:
            return QStringLiteral("NeedsConfirmation");
        case CommandOutcome::Kind::Failed:
            return QStringLiteral("Failed");
        }
        return QStringLiteral("unknown");
    }

    /**
     * Sets up and runs the command of a commandsTakeEffect row on @p fixture: `new` creates a
     * White repertoire at `w.csrt`; `open` opens populatedRepertoire() for Black stored at
     * `p.csrt`; `saveAs` writes a clean copy open at `a.csrt` to `b.csrt`; `close` closes a
     * clean copy open at `a.csrt`.
     *
     * @returns the view model's outcome.
     */
    CommandOutcome runSuccessRow(Fixture &fixture, const QString &row) {
        if (row == QStringLiteral("new")) {
            return fixture.vm.newRepertoire(Colour::White, QStringLiteral("w.csrt"));
        }
        if (row == QStringLiteral("open")) {
            fixture.fake.files[QStringLiteral("p.csrt")] =
                LoadedRepertoire{populatedRepertoire(Colour::Black), false};
            return fixture.vm.open(QStringLiteral("p.csrt"));
        }
        openClean(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        if (row == QStringLiteral("saveAs")) {
            return fixture.vm.saveAs(QStringLiteral("b.csrt"));
        }
        return fixture.vm.close();
    }

    /**
     * Sets up and runs the failing command of a failureMessages row on @p fixture: `invalid`
     * opens `x.csrt`, whose load fails as invalid with `bad json`; `newer` opens `n.csrt`, stored
     * as newer-format; `new` creates a Black repertoire at the unwritable `new.csrt`; `saveAs`
     * writes a clean copy open at `a.csrt` to the unwritable `b.csrt`.
     *
     * @returns the view model's outcome.
     */
    CommandOutcome runFailureRow(Fixture &fixture, const QString &row) {
        if (row == QStringLiteral("invalid")) {
            fixture.fake.loadErrors[QStringLiteral("x.csrt")] =
                RepertoireError{RepertoireError::Kind::Invalid, QStringLiteral("bad json")};
            return fixture.vm.open(QStringLiteral("x.csrt"));
        }
        if (row == QStringLiteral("newer")) {
            fixture.fake.files[QStringLiteral("n.csrt")] =
                LoadedRepertoire{populatedRepertoire(Colour::White), true};
            return fixture.vm.open(QStringLiteral("n.csrt"));
        }
        if (row == QStringLiteral("new")) {
            fixture.fake.unwritable.insert(QStringLiteral("new.csrt"));
            return fixture.vm.newRepertoire(Colour::Black, QStringLiteral("new.csrt"));
        }
        openClean(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        fixture.fake.unwritable.insert(QStringLiteral("b.csrt"));
        return fixture.vm.saveAs(QStringLiteral("b.csrt"));
    }

    /**
     * Runs the guarded command named @p row on @p fixture's view model: `new` creates a Black
     * repertoire at `new.csrt`, `open` opens `p.csrt`, `close` closes and `quit` asks to quit.
     *
     * @returns the view model's outcome.
     */
    CommandOutcome runGuardedRow(Fixture &fixture, const QString &row) {
        if (row == QStringLiteral("new")) {
            return fixture.vm.newRepertoire(Colour::Black, QStringLiteral("new.csrt"));
        }
        if (row == QStringLiteral("open")) {
            return fixture.vm.open(QStringLiteral("p.csrt"));
        }
        if (row == QStringLiteral("close")) {
            return fixture.vm.close();
        }
        return fixture.vm.quit();
    }

    /**
     * Returns the working copy a confirmed guarded command named @p row leaves: an empty Black
     * repertoire for `new`, populatedRepertoire() for Black for `open`, and none for `close`.
     */
    std::optional<Repertoire> confirmedRepertoire(const QString &row) {
        if (row == QStringLiteral("new")) {
            return Repertoire{Colour::Black, PositionGraph{}};
        }
        if (row == QStringLiteral("open")) {
            return populatedRepertoire(Colour::Black);
        }
        return std::nullopt;
    }

    /**
     * Gives @p fixture's working copy, open at `a.csrt`, a new revision that is still unsaved:
     * submits @p candidate while `a.csrt` is unwritable, then makes it writable again.
     */
    void changeUnsaved(Fixture &fixture, const Repertoire &candidate) {
        fixture.fake.unwritable.insert(QStringLiteral("a.csrt"));
        static_cast<void>(fixture.owner.submit(candidate));
        fixture.fake.unwritable.erase(QStringLiteral("a.csrt"));
    }
} // namespace

namespace csrt::test {
    /**
     * Tests of presentation::RepertoireFileViewModel: the window title, the modified flag and
     * command availability. Each case builds its own Fixture.
     */
    class TestRepertoireFileViewModel : public QObject {
        Q_OBJECT
    private slots:
        void startsWithPlainTitle();
        void titleNamesOpenFile();
        void unsavedSetsModified();
        void stateChangedOnEveryChange();
        void commandsTakeEffect_data();
        void commandsTakeEffect();
        void failureMessages_data();
        void failureMessages();
        void unsavedCommandNeedsConfirmation();
        void confirmRepeatsCommand_data();
        void confirmRepeatsCommand();
        void renewedConfirmationStaysPending_data();
        void renewedConfirmationStaysPending();
        void confirmedFailureReported();
        void confirmedQuitAllowed();
        void cancelDropsPending();
        void terminalResultDropsPending_data();
        void terminalResultDropsPending();
        void relaysOpenedColour();
        void nestedConfirmationIsNoOp();
    };

    /**
     * With no repertoire open, the title is the app's name, and the view model is not modified
     * and allows neither Save As nor Close.
     */
    void TestRepertoireFileViewModel::startsWithPlainTitle() {
        const Fixture fixture;

        QCOMPARE(fixture.vm.windowTitle(), plainTitle());
        QVERIFY(!fixture.vm.isModified());
        QVERIFY(!fixture.vm.canSaveAs());
        QVERIFY(!fixture.vm.canClose());
    }

    /**
     * With a clean repertoire open at `dir/a.csrt`, the title names the file without its folder,
     * the view model is not modified, and Save As and Close are available.
     */
    void TestRepertoireFileViewModel::titleNamesOpenFile() {
        Fixture fixture;
        openClean(fixture.fake, fixture.owner, QStringLiteral("dir/a.csrt"));

        QCOMPARE(fixture.vm.windowTitle(), aTitle());
        QVERIFY(!fixture.vm.isModified());
        QVERIFY(fixture.vm.canSaveAs());
        QVERIFY(fixture.vm.canClose());
    }

    /** With an unsaved working copy open, the view model is modified and the title names it. */
    void TestRepertoireFileViewModel::unsavedSetsModified() {
        Fixture fixture;
        openUnsaved(fixture.fake, fixture.owner, QStringLiteral("dir/a.csrt"));

        QVERIFY(fixture.vm.isModified());
        QCOMPARE(fixture.vm.windowTitle(), aTitle());
    }

    /**
     * `stateChanged()` is emitted once for each change of the working copy, and a slot reading
     * the view model when notified sees the new title and modified flag: after an open, a failed
     * write, a Save As and a close.
     */
    void TestRepertoireFileViewModel::stateChangedOnEveryChange() {
        Fixture fixture;
        QStringList titles;
        QList<bool> modified;
        QObject::connect(
            &fixture.vm,
            &RepertoireFileViewModel::stateChanged,
            &fixture.vm,
            [&fixture, &titles, &modified] {
                titles.append(fixture.vm.windowTitle());
                modified.append(fixture.vm.isModified());
            });

        openClean(fixture.fake, fixture.owner, QStringLiteral("dir/a.csrt"));
        fixture.fake.unwritable.insert(QStringLiteral("dir/a.csrt"));
        static_cast<void>(fixture.owner.submit(changedRepertoire(Colour::White)));
        fixture.fake.unwritable.erase(QStringLiteral("dir/a.csrt"));
        static_cast<void>(fixture.owner.saveAs(QStringLiteral("dir/b.csrt")));
        fixture.owner.close();

        QCOMPARE(titles, (QStringList{aTitle(), aTitle(), bTitle(), plainTitle()}));
        QCOMPARE(modified, (QList<bool>{false, true, false, false}));
    }

    /**
     * One row per command that succeeds, run by runSuccessRow(), with whether a repertoire is
     * open afterwards and at which path.
     */
    void TestRepertoireFileViewModel::commandsTakeEffect_data() {
        QTest::addColumn<QString>("row");
        QTest::addColumn<bool>("open");
        QTest::addColumn<QString>("path");

        QTest::newRow("new") << QStringLiteral("new") << true << QStringLiteral("w.csrt");
        QTest::newRow("open") << QStringLiteral("open") << true << QStringLiteral("p.csrt");
        QTest::newRow("saveAs") << QStringLiteral("saveAs") << true << QStringLiteral("b.csrt");
        QTest::newRow("close") << QStringLiteral("close") << false << QString();
    }

    /**
     * Each command, when the use case carries it out, returns `Done` with no message, and the
     * owner shows its effect: open at the row's path, or closed.
     */
    void TestRepertoireFileViewModel::commandsTakeEffect() {
        QFETCH(QString, row);
        QFETCH(bool, open);
        QFETCH(QString, path);
        Fixture fixture;

        const CommandOutcome outcome = runSuccessRow(fixture, row);

        QCOMPARE(kindOf(outcome), QStringLiteral("Done"));
        QVERIFY(outcome.message.isEmpty());
        QCOMPARE(fixture.owner.isOpen(), open);
        QCOMPARE(fixture.owner.activePath(), path);
    }

    /** One row per failing command, run by runFailureRow(), with the message it must show. */
    void TestRepertoireFileViewModel::failureMessages_data() {
        QTest::addColumn<QString>("row");
        QTest::addColumn<QString>("message");

        QTest::newRow("invalid") << QStringLiteral("invalid")
                                 << QStringLiteral("Could not open x.csrt: bad json");
        QTest::newRow("newer") << QStringLiteral("newer")
                               << QStringLiteral(
                                      "Could not open n.csrt: it was written by a newer version "
                                      "of Chess Strategy Review Tool.");
        QTest::newRow("new") << QStringLiteral("new")
                             << QStringLiteral("Could not save new.csrt: disk full");
        QTest::newRow("saveAs") << QStringLiteral("saveAs")
                                << QStringLiteral("Could not save b.csrt: disk full");
    }

    /**
     * A command the use case reports as failed returns `Failed` with display text naming the
     * path and the cause, or the newer-version explanation for a newer-format file.
     */
    void TestRepertoireFileViewModel::failureMessages() {
        QFETCH(QString, row);
        QFETCH(QString, message);
        Fixture fixture;

        const CommandOutcome outcome = runFailureRow(fixture, row);

        QCOMPARE(kindOf(outcome), QStringLiteral("Failed"));
        QCOMPARE(outcome.message, message);
    }

    /**
     * `close()` of an unsaved working copy returns `NeedsConfirmation` and changes neither the
     * owner nor the repository.
     */
    void TestRepertoireFileViewModel::unsavedCommandNeedsConfirmation() {
        Fixture fixture;
        openUnsaved(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        const OwnerSnapshot before = snapshotOf(fixture.owner, fixture.fake);

        const CommandOutcome outcome = fixture.vm.close();

        QCOMPARE(kindOf(outcome), QStringLiteral("NeedsConfirmation"));
        QVERIFY(snapshotOf(fixture.owner, fixture.fake) == before);
    }

    /**
     * One row per guarded command that changes the working copy, run by runGuardedRow(), with
     * the active path the confirmed command leaves (empty once closed).
     */
    void TestRepertoireFileViewModel::confirmRepeatsCommand_data() {
        QTest::addColumn<QString>("row");
        QTest::addColumn<QString>("path");

        QTest::newRow("new") << QStringLiteral("new") << QStringLiteral("new.csrt");
        QTest::newRow("open") << QStringLiteral("open") << QStringLiteral("p.csrt");
        QTest::newRow("close") << QStringLiteral("close") << QString();
    }

    /**
     * A command refused for an unsaved working copy returns `NeedsConfirmation` with no message
     * and changes nothing; `confirmPending()` then repeats it with its arguments, returns `Done`,
     * and leaves the command's effect: the row's working copy, given by confirmedRepertoire(), at
     * the row's path and not unsaved.
     */
    void TestRepertoireFileViewModel::confirmRepeatsCommand() {
        QFETCH(QString, row);
        QFETCH(QString, path);
        Fixture fixture;
        openUnsaved(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        fixture.fake.files[QStringLiteral("p.csrt")] =
            LoadedRepertoire{populatedRepertoire(Colour::Black), false};
        const std::optional<Repertoire> expected = confirmedRepertoire(row);
        const OwnerSnapshot before = snapshotOf(fixture.owner, fixture.fake);

        const CommandOutcome asked = runGuardedRow(fixture, row);
        const OwnerSnapshot afterAsking = snapshotOf(fixture.owner, fixture.fake);
        const CommandOutcome outcome = fixture.vm.confirmPending();

        QCOMPARE(kindOf(asked), QStringLiteral("NeedsConfirmation"));
        QVERIFY(asked.message.isEmpty());
        QVERIFY(afterAsking == before);
        QCOMPARE(kindOf(outcome), QStringLiteral("Done"));
        QVERIFY(fixture.owner.repertoire() == expected);
        QCOMPARE(fixture.owner.activePath(), path);
        QVERIFY(!fixture.owner.isUnsaved());
    }

    /**
     * One row per guarded command that keeps the working copy until confirmed, with whether the
     * confirmed command closes it.
     */
    void TestRepertoireFileViewModel::renewedConfirmationStaysPending_data() {
        QTest::addColumn<QString>("row");
        QTest::addColumn<bool>("closes");

        QTest::newRow("close") << QStringLiteral("close") << true;
        QTest::newRow("quit") << QStringLiteral("quit") << false;
    }

    /**
     * Each time the working copy changes, still unsaved, before `confirmPending()`, the
     * confirmation returns `NeedsConfirmation`, changes nothing, and keeps the command pending:
     * after two such changes, a `confirmPending()` with no change in between returns `Done` and,
     * for Close, closes the working copy, while Quit leaves it as it was.
     */
    void TestRepertoireFileViewModel::renewedConfirmationStaysPending() {
        QFETCH(QString, row);
        QFETCH(bool, closes);
        Fixture fixture;
        openUnsaved(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        static_cast<void>(runGuardedRow(fixture, row));
        changeUnsaved(fixture, changedAgainRepertoire(Colour::White));
        const OwnerSnapshot beforeFirst = snapshotOf(fixture.owner, fixture.fake);

        const CommandOutcome first = fixture.vm.confirmPending();
        const OwnerSnapshot afterFirst = snapshotOf(fixture.owner, fixture.fake);
        changeUnsaved(fixture, changedRepertoire(Colour::White));
        const OwnerSnapshot beforeSecond = snapshotOf(fixture.owner, fixture.fake);
        const CommandOutcome second = fixture.vm.confirmPending();
        const OwnerSnapshot afterSecond = snapshotOf(fixture.owner, fixture.fake);
        const CommandOutcome third = fixture.vm.confirmPending();

        QCOMPARE(kindOf(first), QStringLiteral("NeedsConfirmation"));
        QVERIFY(afterFirst == beforeFirst);
        QCOMPARE(kindOf(second), QStringLiteral("NeedsConfirmation"));
        QVERIFY(afterSecond == beforeSecond);
        QCOMPARE(kindOf(third), QStringLiteral("Done"));
        QCOMPARE(fixture.owner.isOpen(), !closes);
        if (!closes) {
            QVERIFY(snapshotOf(fixture.owner, fixture.fake) == beforeSecond);
        }
    }

    /**
     * A New refused for an unsaved working copy writes nothing until confirmed; confirmed, a
     * write that fails returns `Failed` with the path and cause, and leaves the unsaved working
     * copy at its path.
     */
    void TestRepertoireFileViewModel::confirmedFailureReported() {
        Fixture fixture;
        openUnsaved(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        fixture.fake.unwritable.insert(QStringLiteral("new.csrt"));
        const OwnerSnapshot before = snapshotOf(fixture.owner, fixture.fake);

        const CommandOutcome asked =
            fixture.vm.newRepertoire(Colour::Black, QStringLiteral("new.csrt"));
        const OwnerSnapshot afterAsking = snapshotOf(fixture.owner, fixture.fake);
        const CommandOutcome outcome = fixture.vm.confirmPending();

        QCOMPARE(kindOf(asked), QStringLiteral("NeedsConfirmation"));
        QVERIFY(afterAsking == before);
        QCOMPARE(kindOf(outcome), QStringLiteral("Failed"));
        QCOMPARE(outcome.message, QStringLiteral("Could not save new.csrt: disk full"));
        QVERIFY(fixture.owner.repertoire() == changedRepertoire(Colour::White));
        QCOMPARE(fixture.owner.activePath(), QStringLiteral("a.csrt"));
        QVERIFY(fixture.owner.isUnsaved());
    }

    /**
     * `quit()` with an unsaved working copy returns `NeedsConfirmation`, and `confirmPending()`
     * then returns `Done`, allowing the app to quit, with the owner and repository unchanged.
     */
    void TestRepertoireFileViewModel::confirmedQuitAllowed() {
        Fixture fixture;
        openUnsaved(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        const OwnerSnapshot before = snapshotOf(fixture.owner, fixture.fake);

        const CommandOutcome asked = fixture.vm.quit();
        const CommandOutcome confirmed = fixture.vm.confirmPending();

        QCOMPARE(kindOf(asked), QStringLiteral("NeedsConfirmation"));
        QCOMPARE(kindOf(confirmed), QStringLiteral("Done"));
        QVERIFY(snapshotOf(fixture.owner, fixture.fake) == before);
    }

    /**
     * `cancelPending()` drops a refused `close()`: a later `confirmPending()` returns `Done` and
     * runs nothing, so the working copy stays open and unsaved.
     */
    void TestRepertoireFileViewModel::cancelDropsPending() {
        Fixture fixture;
        openUnsaved(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));

        const CommandOutcome asked = fixture.vm.close();
        fixture.vm.cancelPending();
        const CommandOutcome confirmed = fixture.vm.confirmPending();

        QCOMPARE(kindOf(asked), QStringLiteral("NeedsConfirmation"));
        QCOMPARE(kindOf(confirmed), QStringLiteral("Done"));
        QVERIFY(fixture.owner.isOpen());
        QVERIFY(fixture.owner.isUnsaved());
    }

    /** Rows for a Save As that succeeds and one that fails, with the outcome it returns. */
    void TestRepertoireFileViewModel::terminalResultDropsPending_data() {
        QTest::addColumn<bool>("writable");
        QTest::addColumn<QString>("kind");

        QTest::newRow("saveAs") << true << QStringLiteral("Done");
        QTest::newRow("failedSaveAs") << false << QStringLiteral("Failed");
    }

    /**
     * A command that ends `Done` or `Failed` drops the pending command: after a refused
     * `close()`, a Save As to `b.csrt` returns the row's outcome, and a later `confirmPending()`
     * returns `Done` and runs nothing, so the working copy stays open as the Save As left it.
     */
    void TestRepertoireFileViewModel::terminalResultDropsPending() {
        QFETCH(bool, writable);
        QFETCH(QString, kind);
        Fixture fixture;
        openUnsaved(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        static_cast<void>(fixture.vm.close());
        if (!writable) {
            fixture.fake.unwritable.insert(QStringLiteral("b.csrt"));
        }

        const CommandOutcome saved = fixture.vm.saveAs(QStringLiteral("b.csrt"));
        const OwnerSnapshot afterSave = snapshotOf(fixture.owner, fixture.fake);
        const CommandOutcome confirmed = fixture.vm.confirmPending();

        QCOMPARE(kindOf(saved), kind);
        QCOMPARE(kindOf(confirmed), QStringLiteral("Done"));
        QVERIFY(fixture.owner.isOpen());
        QVERIFY(snapshotOf(fixture.owner, fixture.fake) == afterSave);
    }

    /**
     * `repertoireOpened()` carries the colour of each repertoire opened: Black for an Open of a
     * Black repertoire, then White for a New White.
     */
    void TestRepertoireFileViewModel::relaysOpenedColour() {
        Fixture fixture;
        fixture.fake.files[QStringLiteral("p.csrt")] =
            LoadedRepertoire{populatedRepertoire(Colour::Black), false};
        QSignalSpy openedSpy(&fixture.vm, &RepertoireFileViewModel::repertoireOpened);

        static_cast<void>(fixture.vm.open(QStringLiteral("p.csrt")));
        static_cast<void>(fixture.vm.newRepertoire(Colour::White, QStringLiteral("w.csrt")));

        QCOMPARE(openedSpy.count(), 2);
        QVERIFY(openedSpy.at(0).at(0).value<Colour>() == Colour::Black);
        QVERIFY(openedSpy.at(1).at(0).value<Colour>() == Colour::White);
    }

    /**
     * A `confirmPending()` made from a `stateChanged()` slot while a confirmed Close is running
     * finds nothing pending: it returns `Done` and does nothing, and the outer Close completes.
     */
    void TestRepertoireFileViewModel::nestedConfirmationIsNoOp() {
        Fixture fixture;
        openUnsaved(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        static_cast<void>(fixture.vm.close());
        QStringList nestedKinds;
        QObject::connect(
            &fixture.vm,
            &RepertoireFileViewModel::stateChanged,
            &fixture.vm,
            [&fixture, &nestedKinds] { nestedKinds.append(kindOf(fixture.vm.confirmPending())); });

        const CommandOutcome outcome = fixture.vm.confirmPending();

        QCOMPARE(kindOf(outcome), QStringLiteral("Done"));
        QCOMPARE(nestedKinds, QStringList{QStringLiteral("Done")});
        QVERIFY(!fixture.owner.isOpen());
        QVERIFY(fixture.fake.saves.empty());
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestRepertoireFileViewModel)
#include "test_repertoire_file_vm.moc"
