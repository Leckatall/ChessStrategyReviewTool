/**
 * @file
 * Tests that navigation through application::PlayOnBoard leaves an open repertoire alone. Each
 * case builds a Fixture: a real application::Session and application::SessionRepertoire on a
 * test::FakeRepertoireRepository, with the use cases that reach them.
 */

#include <variant>
#include <QObject>
#include <QString>
#include <QStringList>
#include <QTest>

#include "notation/arrow.h"
#include "notation/uci_move.h"
#include "session/session.h"
#include "session/session_repertoire.h"
#include "support/fake_repertoire_repository.h"
#include "support/owner_snapshot.h"
#include "support/squares.h"
#include "support/working_copies.h"
#include "usecases/manage_repertoire_file.h"
#include "usecases/play_on_board.h"

using csrt::application::FileDone;
using csrt::application::FileResult;
using csrt::application::ManageRepertoireFile;
using csrt::application::PlayOnBoard;
using csrt::application::Session;
using csrt::application::SessionRepertoire;
using csrt::domain::Arrow;
using csrt::domain::UCIMove;
using csrt::test::FakeRepertoireRepository;

namespace {
    /**
     * The objects a case works with, each declared after the ones it uses so that it is
     * destroyed first.
     */
    struct Fixture {
        /// The repository the owner and the file use case read and write through.
        FakeRepertoireRepository fake;
        /// The board that navigation changes.
        Session session;
        /// The owner of the working copy, writing through #fake.
        SessionRepertoire owner{fake};
        /// The file use case, coordinating #owner, #session and #fake.
        ManageRepertoireFile files{owner, session, fake};
        /// The navigation use case, reaching only #session.
        PlayOnBoard play{session};
    };

    /** Returns the moves @p session has played, oldest first, as UCI text Qt Test can print. */
    QStringList historyOf(const Session &session) {
        QStringList moves;
        for (const UCIMove &move : session.board().history()) {
            moves.append(QString::fromStdString(move.value()));
        }
        return moves;
    }
} // namespace

namespace csrt::test {
    /**
     * Tests of navigation with a repertoire open: application::PlayOnBoard changes the board and
     * never the working copy held by application::SessionRepertoire. Each case builds its own
     * Fixture.
     */
    class TestNavigationWithRepertoire : public QObject {
        Q_OBJECT
    private slots:
        void playAndUndoLeaveRepertoireAlone_data();
        void playAndUndoLeaveRepertoireAlone();
        void closeThenUndo();
    };

    /** A clean working copy, and an unsaved one. */
    void TestNavigationWithRepertoire::playAndUndoLeaveRepertoireAlone_data() {
        QTest::addColumn<bool>("unsaved");

        QTest::newRow("clean") << false;
        QTest::newRow("unsaved") << true;
    }

    /**
     * Playing 1. e4, drawing an arrow from e7 to e5, taking 1. e4 back and playing 1. Nf3 each
     * change the board as they should, and leave the row's working copy, its path, its unsaved
     * flag and its revision as they were, with no `SessionRepertoire::changed()` emitted.
     */
    void TestNavigationWithRepertoire::playAndUndoLeaveRepertoireAlone() {
        QFETCH(bool, unsaved);
        Fixture fixture;
        if (unsaved) {
            openUnsaved(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        } else {
            openClean(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        }
        const OwnerSnapshot before = snapshotOf(fixture.owner, fixture.fake);
        OwnerRecorder recorder(fixture.owner, fixture.fake);

        QVERIFY(fixture.play.playMove(E2, E4));
        QCOMPARE(historyOf(fixture.session), QStringList{QStringLiteral("e2e4")});
        QVERIFY(fixture.session.arrows().empty());
        QVERIFY(snapshotOf(fixture.owner, fixture.fake) == before);

        QVERIFY(fixture.play.drawArrow(Arrow{E7, E5}));
        QCOMPARE(historyOf(fixture.session), QStringList{QStringLiteral("e2e4")});
        QCOMPARE(fixture.session.arrows().size(), 1u);
        QVERIFY(snapshotOf(fixture.owner, fixture.fake) == before);

        QVERIFY(fixture.play.undoMove());
        QVERIFY(historyOf(fixture.session).isEmpty());
        QVERIFY(fixture.session.arrows().empty());
        QVERIFY(snapshotOf(fixture.owner, fixture.fake) == before);

        QVERIFY(fixture.play.playMove(G1, F3));
        QCOMPARE(historyOf(fixture.session), QStringList{QStringLiteral("g1f3")});
        QVERIFY(fixture.session.arrows().empty());
        QVERIFY(snapshotOf(fixture.owner, fixture.fake) == before);

        QVERIFY(recorder.snapshots.isEmpty());
    }

    /** A move played before `ManageRepertoireFile::close()` can be taken back after it. */
    void TestNavigationWithRepertoire::closeThenUndo() {
        Fixture fixture;
        openClean(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        static_cast<void>(fixture.play.playMove(E2, E4));

        const FileResult result = fixture.files.close();
        const bool undone = fixture.play.undoMove();

        QVERIFY(std::holds_alternative<FileDone>(result));
        QVERIFY(undone);
        QVERIFY(historyOf(fixture.session).isEmpty());
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestNavigationWithRepertoire)
#include "test_navigation_with_repertoire.moc"
