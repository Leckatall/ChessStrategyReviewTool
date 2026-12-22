/**
 * @file
 * Tests for application::ManageRepertoireFile. Each case builds a Fixture: a real
 * application::Session and application::SessionRepertoire on a test::FakeRepertoireRepository.
 */

#include <cstddef>
#include <optional>
#include <variant>
#include <vector>
#include <QObject>
#include <QSignalSpy>
#include <QString>
#include <QStringList>
#include <QTest>

#include "notation/arrow.h"
#include "notation/colour.h"
#include "notation/square.h"
#include "notation/uci_move.h"
#include "ports/repertoire_repository.h"
#include "repertoire/position_graph.h"
#include "repertoire/repertoire.h"
#include "session/session.h"
#include "session/session_repertoire.h"
#include "support/fake_repertoire_repository.h"
#include "support/owner_snapshot.h"
#include "support/repertoires.h"
#include "support/working_copies.h"
#include "usecases/confirmation.h"
#include "usecases/manage_repertoire_file.h"

using csrt::application::FileDone;
using csrt::application::FileFailure;
using csrt::application::FileResult;
using csrt::application::LoadedRepertoire;
using csrt::application::ManageRepertoireFile;
using csrt::application::NeedsConfirmation;
using csrt::application::RepertoireError;
using csrt::application::Revision;
using csrt::application::Session;
using csrt::application::SessionRepertoire;
using csrt::domain::Arrow;
using csrt::domain::Colour;
using csrt::domain::PositionGraph;
using csrt::domain::Repertoire;
using csrt::domain::Square;
using csrt::domain::UCIMove;
using csrt::test::FakeRepertoireRepository;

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
        /// The use case under test, coordinating #owner, #session and #fake.
        ManageRepertoireFile files{owner, session, fake};
    };

    /** Plays 1. e4 on @p session and draws an arrow from e7 to e5, without checking either. */
    void moveBoard(Session &session) {
        static_cast<void>(session.playMove(UCIMove{"e2e4"}));
        static_cast<void>(session.addArrow(Arrow{Square{"e7"}, Square{"e5"}}));
    }

    /** Returns the moves @p session has played, oldest first, as UCI text Qt Test can print. */
    QStringList historyOf(const Session &session) {
        QStringList moves;
        for (const UCIMove &move : session.board().history()) {
            moves.append(QString::fromStdString(move.value()));
        }
        return moves;
    }

    /** Returns the paths @p fake has saved to, oldest first, as a list Qt Test can print. */
    QStringList savesOf(const FakeRepertoireRepository &fake) {
        return {fake.saves.begin(), fake.saves.end()};
    }

    /** Returns the paths @p fake has loaded, oldest first, as a list Qt Test can print. */
    QStringList loadsOf(const FakeRepertoireRepository &fake) {
        return {fake.loads.begin(), fake.loads.end()};
    }

    /**
     * Adds a `command` column with one row per guarded command: `new`, `open`, `close` and
     * `quit`, each run by runCommand().
     */
    void addCommandRows() {
        QTest::addColumn<QString>("command");

        QTest::newRow("new") << QStringLiteral("new");
        QTest::newRow("open") << QStringLiteral("open");
        QTest::newRow("close") << QStringLiteral("close");
        QTest::newRow("quit") << QStringLiteral("quit");
    }

    /**
     * Prepares @p fake for @p command: for `open`, stores populatedRepertoire() for Black at
     * `p.csrt`, not newer-format. Other commands need nothing.
     */
    void seedCommand(FakeRepertoireRepository &fake, const QString &command) {
        if (command == QStringLiteral("open")) {
            fake.files[QStringLiteral("p.csrt")] =
                LoadedRepertoire{csrt::test::populatedRepertoire(Colour::Black), false};
        }
    }

    /**
     * Runs the guarded @p command on @p files with @p confirmed: `new` creates a Black
     * repertoire at `new.csrt`, `open` opens `p.csrt`, and `close` and `quit` take no path.
     *
     * @returns the command's result.
     */
    FileResult runCommand(
        ManageRepertoireFile &files,
        const QString &command,
        std::optional<Revision> confirmed) {
        if (command == QStringLiteral("new")) {
            return files.newRepertoire(Colour::Black, QStringLiteral("new.csrt"), confirmed);
        }
        if (command == QStringLiteral("open")) {
            return files.open(QStringLiteral("p.csrt"), confirmed);
        }
        if (command == QStringLiteral("close")) {
            return files.close(confirmed);
        }
        return files.quit(confirmed);
    }

    /** One call of the slot connected to ManageRepertoireFile::repertoireOpened(). */
    struct OpenedCall {
        Colour colour = Colour::White; ///< The colour the signal carried.
        bool ownerOpen = false;        ///< Whether the owner was open when the slot ran.
        std::size_t historySize = 0;   ///< The session's history length when the slot ran.
        std::size_t arrowCount = 0;    ///< How many arrows the session held when the slot ran.
        /// How many `Session::positionChanged()` the spy had recorded when the slot ran.
        qsizetype positionsAnnounced = 0;
    };

    /**
     * Connects a slot to `fixture.files`' `ManageRepertoireFile::repertoireOpened()` that appends
     * one OpenedCall to @p calls per emission, sampling the owner, the session and
     * @p positionSpy as it runs. The connection ends when `fixture.files` is destroyed.
     *
     * @param fixture The fixture whose use case, owner and session are watched.
     * @param positionSpy A spy on `fixture.session`'s `Session::positionChanged()`.
     * @param calls Receives one entry per emission, oldest first.
     */
    void recordOpened(
        Fixture &fixture,
        const QSignalSpy &positionSpy,
        std::vector<OpenedCall> &calls) {
        QObject::connect(
            &fixture.files,
            &ManageRepertoireFile::repertoireOpened,
            &fixture.files,
            [&fixture, &positionSpy, &calls](Colour colour) {
                calls.push_back(
                    OpenedCall{
                        colour,
                        fixture.owner.isOpen(),
                        fixture.session.board().history().size(),
                        fixture.session.arrows().size(),
                        positionSpy.count()});
            });
    }
} // namespace

namespace csrt::test {
    /**
     * Tests of application::ManageRepertoireFile: its reads of the working copy, the New, Open,
     * Save As, Close and quit commands, and the discard guard. Each case builds its own Fixture.
     */
    class TestManageRepertoireFile : public QObject {
        Q_OBJECT
    private slots:
        void startsWithNothingOpen();
        void openInstallsPopulatedFile();
        void openReadFailureChangesNothing_data();
        void openReadFailureChangesNothing();
        void openNewerFormatRefused();
        void openResetsNavigationAndAnnounces();
        void newWritesEmptyRepertoire_data();
        void newWritesEmptyRepertoire();
        void newWriteFailureChangesNothing();
        void saveAsWritesWorkingCopy_data();
        void saveAsWritesWorkingCopy();
        void saveAsFailureReported();
        void closeKeepsNavigation();
        void unsavedCommandsAsk_data();
        void unsavedCommandsAsk();
        void staleRevisionAsksAgain_data();
        void staleRevisionAsksAgain();
        void confirmedCommandsProceed_data();
        void confirmedCommandsProceed();
        void cleanNeverAsks_data();
        void cleanNeverAsks();
        void revisionNowCleanProceeds();
        void openFailureBeforeGuard();
        void failedConfirmedNewKeepsCopy();
    };

    /**
     * With no repertoire open, the use case reports nothing open: no active path, not unsaved and
     * no colour.
     */
    void TestManageRepertoireFile::startsWithNothingOpen() {
        const Fixture fixture;

        QVERIFY(!fixture.files.isOpen());
        QVERIFY(fixture.files.activePath().isEmpty());
        QVERIFY(!fixture.files.isUnsaved());
        QVERIFY(!fixture.files.colour().has_value());
    }

    /**
     * `open()` of an eligible file installs the complete repertoire at that path, not unsaved,
     * without writing, and relays the owner's change through `stateChanged()` once.
     */
    void TestManageRepertoireFile::openInstallsPopulatedFile() {
        Fixture fixture;
        fixture.fake.files[QStringLiteral("p.csrt")] =
            LoadedRepertoire{populatedRepertoire(Colour::Black), false};
        QSignalSpy stateSpy(&fixture.files, &ManageRepertoireFile::stateChanged);

        const FileResult result = fixture.files.open(QStringLiteral("p.csrt"));

        QVERIFY(std::holds_alternative<FileDone>(result));
        QVERIFY(fixture.owner.repertoire() == populatedRepertoire(Colour::Black));
        QVERIFY(fixture.files.isOpen());
        QCOMPARE(fixture.files.activePath(), QStringLiteral("p.csrt"));
        QVERIFY(!fixture.files.isUnsaved());
        QCOMPARE(fixture.files.colour(), std::optional<Colour>{Colour::Black});
        QVERIFY(fixture.fake.saves.empty());
        QCOMPARE(stateSpy.count(), 1);
    }

    /** Each kind of load error, with the failure kind `open()` reports for it. */
    void TestManageRepertoireFile::openReadFailureChangesNothing_data() {
        QTest::addColumn<RepertoireError::Kind>("error");
        QTest::addColumn<FileFailure::Kind>("expected");

        QTest::newRow("Unreadable")
            << RepertoireError::Kind::Unreadable << FileFailure::Kind::Unreadable;
        QTest::newRow("NotARepertoire")
            << RepertoireError::Kind::NotARepertoire << FileFailure::Kind::NotARepertoire;
        QTest::newRow("UnsupportedVersion")
            << RepertoireError::Kind::UnsupportedVersion << FileFailure::Kind::UnsupportedVersion;
        QTest::newRow("Invalid") << RepertoireError::Kind::Invalid << FileFailure::Kind::Invalid;
    }

    /**
     * `open()` of a file whose load fails reports the row's kind with the path and the load's
     * cause, and changes neither the unsaved working copy nor the moved board.
     */
    void TestManageRepertoireFile::openReadFailureChangesNothing() {
        QFETCH(RepertoireError::Kind, error);
        QFETCH(FileFailure::Kind, expected);
        Fixture fixture;
        fixture.fake.loadErrors[QStringLiteral("bad.csrt")] =
            RepertoireError{error, QStringLiteral("cause text")};
        openUnsaved(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        moveBoard(fixture.session);
        const OwnerSnapshot before = snapshotOf(fixture.owner, fixture.fake);

        const FileResult result = fixture.files.open(QStringLiteral("bad.csrt"));

        const auto *failure = std::get_if<FileFailure>(&result);
        QVERIFY(failure != nullptr);
        QCOMPARE(failure->kind, expected);
        QCOMPARE(failure->path, QStringLiteral("bad.csrt"));
        QCOMPARE(failure->detail, QStringLiteral("cause text"));
        QVERIFY(snapshotOf(fixture.owner, fixture.fake) == before);
        QCOMPARE(historyOf(fixture.session), QStringList{QStringLiteral("e2e4")});
        QCOMPARE(fixture.session.arrows().size(), 1u);
        QVERIFY(fixture.fake.saves.empty());
    }

    /**
     * `open()` of a file written by a newer minor version refuses it with no detail, and changes
     * neither the unsaved working copy, the file nor the moved board, which is not announced.
     */
    void TestManageRepertoireFile::openNewerFormatRefused() {
        Fixture fixture;
        fixture.fake.files[QStringLiteral("n.csrt")] =
            LoadedRepertoire{populatedRepertoire(Colour::White), true};
        openUnsaved(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        moveBoard(fixture.session);
        const OwnerSnapshot before = snapshotOf(fixture.owner, fixture.fake);
        QSignalSpy positionSpy(&fixture.session, &Session::positionChanged);

        const FileResult result = fixture.files.open(QStringLiteral("n.csrt"));

        const auto *failure = std::get_if<FileFailure>(&result);
        QVERIFY(failure != nullptr);
        QCOMPARE(failure->kind, FileFailure::Kind::NewerFormat);
        QCOMPARE(failure->path, QStringLiteral("n.csrt"));
        QVERIFY(failure->detail.isEmpty());
        QVERIFY(snapshotOf(fixture.owner, fixture.fake) == before);
        QVERIFY(fixture.fake.saves.empty());
        const LoadedRepertoire &stored = fixture.fake.files.at(QStringLiteral("n.csrt"));
        QVERIFY(stored.repertoire == populatedRepertoire(Colour::White));
        QVERIFY(stored.newerFormat);
        QCOMPARE(historyOf(fixture.session), QStringList{QStringLiteral("e2e4")});
        QCOMPARE(fixture.session.arrows().size(), 1u);
        QCOMPARE(positionSpy.count(), 0);
    }

    /**
     * After a successful `open()` the moved board is back at the start with no arrows, announced
     * once, and `repertoireOpened()` is emitted once, after the reset, with the repertoire's
     * colour and the owner already open.
     */
    void TestManageRepertoireFile::openResetsNavigationAndAnnounces() {
        Fixture fixture;
        fixture.fake.files[QStringLiteral("p.csrt")] =
            LoadedRepertoire{populatedRepertoire(Colour::Black), false};
        moveBoard(fixture.session);
        QSignalSpy positionSpy(&fixture.session, &Session::positionChanged);
        std::vector<OpenedCall> calls;
        recordOpened(fixture, positionSpy, calls);

        static_cast<void>(fixture.files.open(QStringLiteral("p.csrt")));

        QVERIFY(historyOf(fixture.session).isEmpty());
        QVERIFY(fixture.session.arrows().empty());
        QCOMPARE(positionSpy.count(), 1);
        QCOMPARE(calls.size(), 1u);
        QCOMPARE(calls.front().colour, Colour::Black);
        QVERIFY(calls.front().ownerOpen);
        QCOMPARE(calls.front().historySize, 0u);
        QCOMPARE(calls.front().arrowCount, 0u);
        QCOMPARE(calls.front().positionsAnnounced, 1);
    }

    /** Each colour a new repertoire can have. */
    void TestManageRepertoireFile::newWritesEmptyRepertoire_data() {
        QTest::addColumn<Colour>("colour");

        QTest::newRow("White") << Colour::White;
        QTest::newRow("Black") << Colour::Black;
    }

    /**
     * `newRepertoire()` over a clean, populated working copy writes an empty repertoire of the
     * row's colour to the path and opens it there, not unsaved, then resets the moved board and
     * emits `repertoireOpened()` once with that colour, after the fresh navigation has been
     * announced.
     */
    void TestManageRepertoireFile::newWritesEmptyRepertoire() {
        QFETCH(Colour, colour);
        const Repertoire empty{colour, PositionGraph{}};
        Fixture fixture;
        openClean(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        moveBoard(fixture.session);
        QSignalSpy positionSpy(&fixture.session, &Session::positionChanged);
        std::vector<OpenedCall> calls;
        recordOpened(fixture, positionSpy, calls);

        const FileResult result = fixture.files.newRepertoire(colour, QStringLiteral("new.csrt"));

        QCOMPARE(savesOf(fixture.fake), QStringList{QStringLiteral("new.csrt")});
        const auto loaded = fixture.fake.load(QStringLiteral("new.csrt"));
        QVERIFY(loaded.has_value());
        QVERIFY(loaded->repertoire == empty);
        QVERIFY(!loaded->newerFormat);
        QVERIFY(std::holds_alternative<FileDone>(result));
        QVERIFY(fixture.owner.repertoire() == empty);
        QCOMPARE(fixture.owner.activePath(), QStringLiteral("new.csrt"));
        QVERIFY(!fixture.owner.isUnsaved());
        QVERIFY(historyOf(fixture.session).isEmpty());
        QVERIFY(fixture.session.arrows().empty());
        QCOMPARE(positionSpy.count(), 1);
        QCOMPARE(calls.size(), 1u);
        QCOMPARE(calls.front().colour, colour);
        QVERIFY(calls.front().ownerOpen);
        QCOMPARE(calls.front().historySize, 0u);
        QCOMPARE(calls.front().arrowCount, 0u);
        QCOMPARE(calls.front().positionsAnnounced, 1);
    }

    /**
     * `newRepertoire()` to an unwritable path reports the write's failure and changes nothing but
     * the repository's record of the attempted save: the clean working copy, the moved board and
     * `repertoireOpened()` are untouched.
     */
    void TestManageRepertoireFile::newWriteFailureChangesNothing() {
        Fixture fixture;
        openClean(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        fixture.fake.unwritable.insert(QStringLiteral("new.csrt"));
        moveBoard(fixture.session);
        OwnerSnapshot expected = snapshotOf(fixture.owner, fixture.fake);
        expected.saves += 1;
        QSignalSpy openedSpy(&fixture.files, &ManageRepertoireFile::repertoireOpened);

        const FileResult result =
            fixture.files.newRepertoire(Colour::Black, QStringLiteral("new.csrt"));

        const auto *failure = std::get_if<FileFailure>(&result);
        QVERIFY(failure != nullptr);
        QCOMPARE(failure->kind, FileFailure::Kind::Unwritable);
        QCOMPARE(failure->path, QStringLiteral("new.csrt"));
        QCOMPARE(failure->detail, QStringLiteral("disk full"));
        QVERIFY(snapshotOf(fixture.owner, fixture.fake) == expected);
        QCOMPARE(historyOf(fixture.session), QStringList{QStringLiteral("e2e4")});
        QCOMPARE(fixture.session.arrows().size(), 1u);
        QCOMPARE(openedSpy.count(), 0);
    }

    /** Save As to another path, and to the working copy's active path. */
    void TestManageRepertoireFile::saveAsWritesWorkingCopy_data() {
        QTest::addColumn<QString>("path");

        QTest::newRow("other") << QStringLiteral("b.csrt");
        QTest::newRow("active") << QStringLiteral("a.csrt");
    }

    /**
     * `saveAs()` writes the complete unsaved working copy to the row's path, which becomes the
     * active path, not unsaved; another path leaves the previous file as it was, and the moved
     * board is untouched and not announced.
     */
    void TestManageRepertoireFile::saveAsWritesWorkingCopy() {
        QFETCH(QString, path);
        Fixture fixture;
        openUnsaved(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        moveBoard(fixture.session);
        QSignalSpy positionSpy(&fixture.session, &Session::positionChanged);

        const FileResult result = fixture.files.saveAs(path);

        QCOMPARE(savesOf(fixture.fake), QStringList{path});
        const auto loaded = fixture.fake.load(path);
        QVERIFY(loaded.has_value());
        QVERIFY(loaded->repertoire == changedRepertoire(Colour::White));
        QVERIFY(!loaded->newerFormat);
        QVERIFY(std::holds_alternative<FileDone>(result));
        if (path != QStringLiteral("a.csrt")) {
            QVERIFY(
                fixture.fake.files.at(QStringLiteral("a.csrt")).repertoire ==
                populatedRepertoire(Colour::White));
        }
        QCOMPARE(fixture.files.activePath(), path);
        QVERIFY(!fixture.files.isUnsaved());
        QCOMPARE(historyOf(fixture.session), QStringList{QStringLiteral("e2e4")});
        QCOMPARE(fixture.session.arrows().size(), 1u);
        QCOMPARE(positionSpy.count(), 0);
    }

    /**
     * `saveAs()` to an unwritable path reports the write's failure and changes nothing but the
     * repository's record of the attempted save, leaving the moved board as it was.
     */
    void TestManageRepertoireFile::saveAsFailureReported() {
        Fixture fixture;
        openUnsaved(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        fixture.fake.unwritable.insert(QStringLiteral("b.csrt"));
        moveBoard(fixture.session);
        OwnerSnapshot expected = snapshotOf(fixture.owner, fixture.fake);
        expected.saves += 1;

        const FileResult result = fixture.files.saveAs(QStringLiteral("b.csrt"));

        const auto *failure = std::get_if<FileFailure>(&result);
        QVERIFY(failure != nullptr);
        QCOMPARE(failure->kind, FileFailure::Kind::Unwritable);
        QCOMPARE(failure->path, QStringLiteral("b.csrt"));
        QCOMPARE(failure->detail, QStringLiteral("disk full"));
        QVERIFY(snapshotOf(fixture.owner, fixture.fake) == expected);
        QCOMPARE(historyOf(fixture.session), QStringList{QStringLiteral("e2e4")});
        QCOMPARE(fixture.session.arrows().size(), 1u);
    }

    /**
     * `close()` of a clean working copy releases it and leaves the moved board as it was, not
     * announced; the move played before can still be taken back and a new one played.
     */
    void TestManageRepertoireFile::closeKeepsNavigation() {
        Fixture fixture;
        openClean(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        moveBoard(fixture.session);
        QSignalSpy positionSpy(&fixture.session, &Session::positionChanged);

        const FileResult result = fixture.files.close();

        QVERIFY(std::holds_alternative<FileDone>(result));
        QVERIFY(!fixture.files.isOpen());
        QCOMPARE(historyOf(fixture.session), QStringList{QStringLiteral("e2e4")});
        QCOMPARE(fixture.session.arrows().size(), 1u);
        QCOMPARE(positionSpy.count(), 0);
        QVERIFY(fixture.session.undoMove());
        QVERIFY(fixture.session.playMove(UCIMove{"d2d4"}));
    }

    /** Each guarded command. */
    void TestManageRepertoireFile::unsavedCommandsAsk_data() {
        addCommandRows();
    }

    /**
     * Over an unsaved working copy, the row's command with no confirmed revision asks for
     * confirmation with the current revision and changes nothing: not the working copy, not the
     * moved board, no write and no `repertoireOpened()`. Only `open` has read its file.
     */
    void TestManageRepertoireFile::unsavedCommandsAsk() {
        QFETCH(QString, command);
        Fixture fixture;
        seedCommand(fixture.fake, command);
        openUnsaved(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        moveBoard(fixture.session);
        const OwnerSnapshot before = snapshotOf(fixture.owner, fixture.fake);
        QSignalSpy openedSpy(&fixture.files, &ManageRepertoireFile::repertoireOpened);

        const FileResult result = runCommand(fixture.files, command, std::nullopt);

        const auto *ask = std::get_if<NeedsConfirmation>(&result);
        QVERIFY(ask != nullptr);
        QCOMPARE(ask->revision, before.revision);
        QVERIFY(snapshotOf(fixture.owner, fixture.fake) == before);
        const QStringList expectedLoads = command == QStringLiteral("open") ?
                                              QStringList{QStringLiteral("p.csrt")} :
                                              QStringList{};
        QCOMPARE(loadsOf(fixture.fake), expectedLoads);
        QCOMPARE(historyOf(fixture.session), QStringList{QStringLiteral("e2e4")});
        QCOMPARE(fixture.session.arrows().size(), 1u);
        QVERIFY(fixture.fake.saves.empty());
        QCOMPARE(openedSpy.count(), 0);
    }

    /** Each guarded command. */
    void TestManageRepertoireFile::staleRevisionAsksAgain_data() {
        addCommandRows();
    }

    /**
     * The row's command confirmed for an older revision of a working copy that has changed since,
     * and is still unsaved, asks again with the current revision and changes nothing. The copy
     * changes by a submit whose write to `a.csrt` fails.
     */
    void TestManageRepertoireFile::staleRevisionAsksAgain() {
        QFETCH(QString, command);
        Fixture fixture;
        seedCommand(fixture.fake, command);
        openUnsaved(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        const Revision older = fixture.owner.revision();
        fixture.fake.unwritable.insert(QStringLiteral("a.csrt"));
        static_cast<void>(fixture.owner.submit(changedAgainRepertoire(Colour::White)));
        const OwnerSnapshot before = snapshotOf(fixture.owner, fixture.fake);

        const FileResult result = runCommand(fixture.files, command, older);

        const auto *ask = std::get_if<NeedsConfirmation>(&result);
        QVERIFY(ask != nullptr);
        QVERIFY(before.revision != older);
        QCOMPARE(ask->revision, before.revision);
        QVERIFY(snapshotOf(fixture.owner, fixture.fake) == before);
        if (command == QStringLiteral("open")) {
            QVERIFY(!fixture.fake.loads.empty());
            QCOMPARE(fixture.fake.loads.back(), QStringLiteral("p.csrt"));
        }
    }

    /** Each guarded command. */
    void TestManageRepertoireFile::confirmedCommandsProceed_data() {
        addCommandRows();
    }

    /**
     * Over an unsaved working copy, the row's command confirmed for the current revision is
     * carried out: `new` opens an empty Black repertoire at `new.csrt` and `open` opens
     * `p.csrt`, both not unsaved and resetting the moved board; `close` releases the copy and
     * keeps the board; `quit` changes nothing.
     */
    void TestManageRepertoireFile::confirmedCommandsProceed() {
        QFETCH(QString, command);
        Fixture fixture;
        seedCommand(fixture.fake, command);
        openUnsaved(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        moveBoard(fixture.session);
        const Revision current = fixture.owner.revision();
        const OwnerSnapshot before = snapshotOf(fixture.owner, fixture.fake);

        const FileResult result = runCommand(fixture.files, command, current);

        QVERIFY(before.unsaved);
        QVERIFY(std::holds_alternative<FileDone>(result));
        if (command == QStringLiteral("new")) {
            const Repertoire empty{Colour::Black, PositionGraph{}};
            QVERIFY(fixture.owner.repertoire() == empty);
            QCOMPARE(fixture.owner.activePath(), QStringLiteral("new.csrt"));
            QVERIFY(!fixture.owner.isUnsaved());
            QVERIFY(historyOf(fixture.session).isEmpty());
        } else if (command == QStringLiteral("open")) {
            QVERIFY(fixture.owner.repertoire() == populatedRepertoire(Colour::Black));
            QCOMPARE(fixture.owner.activePath(), QStringLiteral("p.csrt"));
            QVERIFY(!fixture.owner.isUnsaved());
            QVERIFY(historyOf(fixture.session).isEmpty());
        } else if (command == QStringLiteral("close")) {
            QVERIFY(!fixture.owner.isOpen());
            QCOMPARE(historyOf(fixture.session), QStringList{QStringLiteral("e2e4")});
        } else {
            QVERIFY(snapshotOf(fixture.owner, fixture.fake) == before);
        }
    }

    /**
     * Each guarded command over a clean working copy, and `close` and `quit` with nothing open.
     */
    void TestManageRepertoireFile::cleanNeverAsks_data() {
        QTest::addColumn<QString>("command");
        QTest::addColumn<bool>("open");

        QTest::newRow("new, clean") << QStringLiteral("new") << true;
        QTest::newRow("open, clean") << QStringLiteral("open") << true;
        QTest::newRow("close, clean") << QStringLiteral("close") << true;
        QTest::newRow("quit, clean") << QStringLiteral("quit") << true;
        QTest::newRow("close, nothing open") << QStringLiteral("close") << false;
        QTest::newRow("quit, nothing open") << QStringLiteral("quit") << false;
    }

    /**
     * The row's command with no confirmed revision never asks for confirmation when the working
     * copy is clean or no repertoire is open.
     */
    void TestManageRepertoireFile::cleanNeverAsks() {
        QFETCH(QString, command);
        QFETCH(bool, open);
        Fixture fixture;
        seedCommand(fixture.fake, command);
        if (open) {
            openClean(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        }

        const FileResult result = runCommand(fixture.files, command, std::nullopt);

        QVERIFY(!std::holds_alternative<NeedsConfirmation>(result));
    }

    /**
     * `close()` confirmed for a revision whose changes have been saved since closes the copy: it
     * finds nothing left to discard, though the revision has changed. The save is checked to
     * have succeeded and left a clean copy at a new revision, so the confirmation is stale.
     */
    void TestManageRepertoireFile::revisionNowCleanProceeds() {
        Fixture fixture;
        openUnsaved(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        const Revision older = fixture.owner.revision();
        const bool saved = fixture.owner.saveAs(QStringLiteral("a.csrt")).has_value();
        const bool unsavedAfterSave = fixture.owner.isUnsaved();
        const Revision afterSave = fixture.owner.revision();

        const FileResult result = fixture.files.close(older);

        QVERIFY(saved);
        QVERIFY(!unsavedAfterSave);
        QVERIFY(afterSave != older);
        QVERIFY(std::holds_alternative<FileDone>(result));
        QVERIFY(!fixture.files.isOpen());
    }

    /**
     * Over an unsaved working copy, `open()` of a file that fails to load and of a newer-format
     * file each report the failure and never ask for confirmation, changing nothing: not the
     * working copy, and not the moved board, which is not announced.
     */
    void TestManageRepertoireFile::openFailureBeforeGuard() {
        Fixture fixture;
        openUnsaved(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        fixture.fake.loadErrors[QStringLiteral("bad.csrt")] =
            RepertoireError{RepertoireError::Kind::Invalid, QStringLiteral("x")};
        fixture.fake.files[QStringLiteral("n.csrt")] =
            LoadedRepertoire{populatedRepertoire(Colour::White), true};
        moveBoard(fixture.session);
        const OwnerSnapshot before = snapshotOf(fixture.owner, fixture.fake);
        QSignalSpy positionSpy(&fixture.session, &Session::positionChanged);

        const FileResult bad = fixture.files.open(QStringLiteral("bad.csrt"));
        const FileResult newer = fixture.files.open(QStringLiteral("n.csrt"));

        const auto *badFailure = std::get_if<FileFailure>(&bad);
        QVERIFY(badFailure != nullptr);
        QCOMPARE(badFailure->kind, FileFailure::Kind::Invalid);
        const auto *newerFailure = std::get_if<FileFailure>(&newer);
        QVERIFY(newerFailure != nullptr);
        QCOMPARE(newerFailure->kind, FileFailure::Kind::NewerFormat);
        QVERIFY(snapshotOf(fixture.owner, fixture.fake) == before);
        const QStringList expectedLoads{QStringLiteral("bad.csrt"), QStringLiteral("n.csrt")};
        QCOMPARE(loadsOf(fixture.fake), expectedLoads);
        QCOMPARE(historyOf(fixture.session), QStringList{QStringLiteral("e2e4")});
        QCOMPARE(fixture.session.arrows().size(), 1u);
        QCOMPARE(positionSpy.count(), 0);
    }

    /**
     * `newRepertoire()` confirmed for the unsaved copy's revision, whose write fails, reports the
     * failure and keeps the unsaved working copy at `a.csrt` and the moved board.
     */
    void TestManageRepertoireFile::failedConfirmedNewKeepsCopy() {
        Fixture fixture;
        openUnsaved(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        fixture.fake.unwritable.insert(QStringLiteral("new.csrt"));
        moveBoard(fixture.session);
        const Revision current = fixture.owner.revision();
        OwnerSnapshot expected = snapshotOf(fixture.owner, fixture.fake);
        expected.saves += 1;

        const FileResult result =
            fixture.files.newRepertoire(Colour::Black, QStringLiteral("new.csrt"), current);

        const auto *failure = std::get_if<FileFailure>(&result);
        QVERIFY(failure != nullptr);
        QCOMPARE(failure->kind, FileFailure::Kind::Unwritable);
        QCOMPARE(failure->path, QStringLiteral("new.csrt"));
        QCOMPARE(failure->detail, QStringLiteral("disk full"));
        QVERIFY(snapshotOf(fixture.owner, fixture.fake) == expected);
        QCOMPARE(fixture.owner.activePath(), QStringLiteral("a.csrt"));
        QVERIFY(fixture.owner.isUnsaved());
        QVERIFY(fixture.owner.repertoire() == changedRepertoire(Colour::White));
        QCOMPARE(historyOf(fixture.session), QStringList{QStringLiteral("e2e4")});
        QCOMPARE(fixture.session.arrows().size(), 1u);
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestManageRepertoireFile)
#include "test_manage_repertoire_file.moc"
