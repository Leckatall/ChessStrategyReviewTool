/**
 * @file
 * Tests of presentation::BoardViewModel and presentation::ExplorerViewModel after the file
 * commands of presentation::RepertoireFileViewModel. Each case builds a Fixture: the three view
 * models on real application-layer objects, over a test::FakeOpeningExplorer and a
 * test::FakeRepertoireRepository.
 */

#include <optional>
#include <unordered_set>
#include <vector>
#include <QObject>
#include <QString>
#include <QStringList>
#include <QTest>

#include "board/board_vm.h"
#include "explorer/explorer_table_model.h"
#include "explorer/explorer_vm.h"
#include "explorer/move_data.h"
#include "explorer/position_moves.h"
#include "explorer/position_stats.h"
#include "notation/colour.h"
#include "notation/fen.h"
#include "notation/position_key.h"
#include "notation/square.h"
#include "notation/uci_move.h"
#include "ports/repertoire_repository.h"
#include "repertoire/repertoire_file_vm.h"
#include "session/explorer_session.h"
#include "session/session.h"
#include "session/session_repertoire.h"
#include "support/fake_opening_explorer.h"
#include "support/fake_repertoire_repository.h"
#include "support/positions.h"
#include "support/repertoires.h"
#include "support/squares.h"
#include "support/working_copies.h"
#include "usecases/explore_position.h"
#include "usecases/manage_repertoire_file.h"
#include "usecases/play_on_board.h"

using csrt::application::ExplorePosition;
using csrt::application::ExplorerSession;
using csrt::application::LoadedRepertoire;
using csrt::application::ManageRepertoireFile;
using csrt::application::PlayOnBoard;
using csrt::application::Session;
using csrt::application::SessionRepertoire;
using csrt::domain::Arrow;
using csrt::domain::Colour;
using csrt::domain::FEN;
using csrt::domain::MoveData;
using csrt::domain::PositionKey;
using csrt::domain::PositionMoves;
using csrt::domain::PositionStats;
using csrt::domain::Square;
using csrt::domain::UCIMove;
using csrt::presentation::BoardViewModel;
using csrt::presentation::CommandOutcome;
using csrt::presentation::ExplorerTableModel;
using csrt::presentation::ExplorerViewModel;
using csrt::presentation::RepertoireFileViewModel;
using csrt::test::FakeOpeningExplorer;
using csrt::test::FakeRepertoireRepository;
using csrt::test::populatedRepertoire;

namespace {
    /**
     * The objects a case works with, each declared after the ones it uses so that it is
     * destroyed first. Building it asks the explorer for the starting position, which stays
     * pending, and stores populatedRepertoire() for Black at `p.csrt`.
     */
    struct Fixture {
        /// Records the explorer requests and answers when a case tells it to.
        FakeOpeningExplorer explorer;
        /// The repository the owner and the file use case read and write through.
        FakeRepertoireRepository fake;
        /// Owns the board position and the arrows.
        Session session;
        /// Keeps the explorer's replies and knows which requests are pending.
        ExplorerSession results{explorer};
        /// The owner of the working copy, writing through #fake.
        SessionRepertoire owner{fake};
        /// Follows #session's position through #results.
        ExplorePosition explorePosition{session, results};
        /// The use case the board view model plays through.
        PlayOnBoard play{session};
        /// The file use case, coordinating #owner, #session and #fake.
        ManageRepertoireFile files{owner, session, fake};
        /// The board view model whose selection the file commands may clear.
        BoardViewModel board{play};
        /// The explorer view model whose table and summary follow #explorePosition.
        ExplorerViewModel explorerVm{explorePosition};
        /// The view model whose file commands the cases run.
        RepertoireFileViewModel vm{files};

        /** Stores populatedRepertoire() for Black at `p.csrt`. */
        Fixture() {
            fake.files[QStringLiteral("p.csrt")] =
                LoadedRepertoire{populatedRepertoire(Colour::Black), false};
        }
    };

    /** Returns the key of the starting position. */
    PositionKey startKey() {
        return PositionKey(FEN::startingPosition());
    }

    /** Returns the explorer's reply for the position after 1. e4: ten games, all 1... e5. */
    PositionMoves e4Reply() {
        const PositionStats stats{10, 4, 3, 3};
        return {PositionKey(csrt::test::afterE4()), stats, {MoveData{UCIMove("e7e5"), stats}}};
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
     * Runs the command named @p row on @p fixture's file view model: `new` creates a White
     * repertoire at `w.csrt`, and `open` opens `p.csrt`.
     *
     * @returns the view model's outcome.
     */
    CommandOutcome runRow(Fixture &fixture, const QString &row) {
        if (row == QStringLiteral("new")) {
            return fixture.vm.newRepertoire(Colour::White, QStringLiteral("w.csrt"));
        }
        return fixture.vm.open(QStringLiteral("p.csrt"));
    }

    /** Adds a `row` column with the rows `new` and `open`, run by runRow(). */
    void addNewAndOpenRows() {
        QTest::addColumn<QString>("row");

        QTest::newRow("new") << QStringLiteral("new");
        QTest::newRow("open") << QStringLiteral("open");
    }

    /** Returns the moves @p session has played, oldest first, as UCI text Qt Test can print. */
    QStringList historyOf(const Session &session) {
        QStringList moves;
        for (const UCIMove &move : session.board().history()) {
            moves.append(QString::fromStdString(move.value()));
        }
        return moves;
    }

    /** Returns the moves @p explorerVm's table lists, top first, as it displays them. */
    QStringList shownMoves(ExplorerViewModel &explorerVm) {
        ExplorerTableModel *table = explorerVm.tableModel();
        QStringList moves;
        for (int row = 0; row < table->rowCount(); ++row) {
            moves.append(table->data(table->index(row, ExplorerTableModel::MoveName)).toString());
        }
        return moves;
    }
} // namespace

namespace csrt::test {
    /**
     * Tests of the board's selection and the explorer's requests and display after New, Open,
     * Save As and Close, run through presentation::RepertoireFileViewModel. Each case builds its
     * own Fixture.
     */
    class TestFileCommandsOnViews : public QObject {
        Q_OBJECT
    private slots:
        void newAndOpenClearSelection_data();
        void newAndOpenClearSelection();
        void saveAsAndCloseKeepSelection_data();
        void saveAsAndCloseKeepSelection();
        void storedStartShownAtOnce_data();
        void storedStartShownAtOnce();
        void pendingStartWaits_data();
        void pendingStartWaits();
        void failedStartAsksAgain_data();
        void failedStartAsksAgain();
    };

    /** The rows `new` and `open`. */
    void TestFileCommandsOnViews::newAndOpenClearSelection_data() {
        addNewAndOpenRows();
    }

    /**
     * New and Open clear the board: with the e2 pawn selected, its targets e3 and e4 shown and
     * an e7–e5 arrow drawn, the command leaves no selected square, no targets, no arrows and no
     * history.
     */
    void TestFileCommandsOnViews::newAndOpenClearSelection() {
        QFETCH(QString, row);
        Fixture fixture;
        fixture.board.handleSquareClicked(E2);
        fixture.play.drawArrow(Arrow{E7, E5});
        const std::optional<Square> selectedBefore = fixture.board.selectedSquare();
        const std::unordered_set<Square> targetsBefore = fixture.board.targetSquares();
        const std::vector<Arrow> arrowsBefore = fixture.board.arrows();

        const CommandOutcome outcome = runRow(fixture, row);

        QVERIFY(selectedBefore == E2);
        QVERIFY(targetsBefore == (std::unordered_set<Square>{E3, E4}));
        QCOMPARE(arrowsBefore.size(), 1u);
        QVERIFY(arrowsBefore.front().from == E7);
        QVERIFY(arrowsBefore.front().to == E5);
        QCOMPARE(kindOf(outcome), QStringLiteral("Done"));
        QVERIFY(!fixture.board.selectedSquare().has_value());
        QVERIFY(fixture.board.targetSquares().empty());
        QVERIFY(fixture.board.arrows().empty());
        QVERIFY(fixture.session.board().history().empty());
    }

    /**
     * Rows for Save As, a Save As whose write fails and Close, each with the outcome it
     * returns.
     */
    void TestFileCommandsOnViews::saveAsAndCloseKeepSelection_data() {
        QTest::addColumn<QString>("row");
        QTest::addColumn<QString>("kind");

        QTest::newRow("saveAs") << QStringLiteral("saveAs") << QStringLiteral("Done");
        QTest::newRow("failedSaveAs") << QStringLiteral("failedSaveAs") << QStringLiteral("Failed");
        QTest::newRow("close") << QStringLiteral("close") << QStringLiteral("Done");
    }

    /**
     * Save As, successful or failed, and Close leave the board alone: after 1. e4 with the e7
     * pawn selected, the selection, its targets and the history are unchanged.
     */
    void TestFileCommandsOnViews::saveAsAndCloseKeepSelection() {
        QFETCH(QString, row);
        QFETCH(QString, kind);
        Fixture fixture;
        openClean(fixture.fake, fixture.owner, QStringLiteral("a.csrt"));
        fixture.play.playMove(E2, E4);
        fixture.board.handleSquareClicked(E7);
        if (row == QStringLiteral("failedSaveAs")) {
            fixture.fake.unwritable.insert(QStringLiteral("b.csrt"));
        }

        const CommandOutcome outcome = row == QStringLiteral("close") ?
                                           fixture.vm.close() :
                                           fixture.vm.saveAs(QStringLiteral("b.csrt"));

        QCOMPARE(kindOf(outcome), kind);
        QVERIFY(fixture.board.selectedSquare() == E7);
        QVERIFY(fixture.board.targetSquares() == (std::unordered_set<Square>{E6, E5}));
        QCOMPARE(historyOf(fixture.session), QStringList{QStringLiteral("e2e4")});
    }

    /** The rows `new` and `open`. */
    void TestFileCommandsOnViews::storedStartShownAtOnce_data() {
        addNewAndOpenRows();
    }

    /**
     * With the starting position's statistics stored, New and Open show them at once without
     * a request, and replaying 1. e4 shows its stored statistics without a request either.
     */
    void TestFileCommandsOnViews::storedStartShownAtOnce() {
        QFETCH(QString, row);
        Fixture fixture;
        fixture.explorer.reply(startPosition());
        fixture.play.playMove(E2, E4);
        fixture.explorer.reply(e4Reply());
        fixture.explorer.requests.clear();

        const CommandOutcome outcome = runRow(fixture, row);
        const bool askedAfterCommand = !fixture.explorer.requests.empty();
        const QString summaryAfterCommand = fixture.explorerVm.positionSummary();
        fixture.play.playMove(E2, E4);

        QCOMPARE(kindOf(outcome), QStringLiteral("Done"));
        QVERIFY(!askedAfterCommand);
        QCOMPARE(summaryAfterCommand, startSummary());
        QVERIFY(fixture.explorer.requests.empty());
        QCOMPARE(shownMoves(fixture.explorerVm), QStringList{QStringLiteral("e5")});
    }

    /** The rows `new` and `open`. */
    void TestFileCommandsOnViews::pendingStartWaits_data() {
        addNewAndOpenRows();
    }

    /**
     * While the starting position's request is still pending, New and Open ask nothing more,
     * and the explorer keeps showing 1. e4's moves until the reply arrives, then shows the start.
     */
    void TestFileCommandsOnViews::pendingStartWaits() {
        QFETCH(QString, row);
        Fixture fixture;
        fixture.play.playMove(E2, E4);
        fixture.explorer.reply(e4Reply());
        fixture.explorer.requests.clear();

        const CommandOutcome outcome = runRow(fixture, row);
        const bool askedAfterCommand = !fixture.explorer.requests.empty();
        const QStringList shownAfterCommand = shownMoves(fixture.explorerVm);
        fixture.explorer.reply(startPosition());

        QCOMPARE(kindOf(outcome), QStringLiteral("Done"));
        QVERIFY(!askedAfterCommand);
        QCOMPARE(shownAfterCommand, QStringList{QStringLiteral("e5")});
        QCOMPARE(fixture.explorerVm.positionSummary(), startSummary());
    }

    /** The rows `new` and `open`. */
    void TestFileCommandsOnViews::failedStartAsksAgain_data() {
        addNewAndOpenRows();
    }

    /**
     * After the starting position's request has failed, New and Open ask for it again, and when
     * that request fails too the explorer keeps showing 1. e4's moves.
     */
    void TestFileCommandsOnViews::failedStartAsksAgain() {
        QFETCH(QString, row);
        Fixture fixture;
        fixture.explorer.fail(startKey(), QStringLiteral("offline"));
        fixture.play.playMove(E2, E4);
        fixture.explorer.reply(e4Reply());
        fixture.explorer.requests.clear();

        const CommandOutcome outcome = runRow(fixture, row);
        const std::vector<PositionKey> requestsAfterCommand = fixture.explorer.requests;
        fixture.explorer.fail(startKey(), QStringLiteral("offline"));

        QCOMPARE(kindOf(outcome), QStringLiteral("Done"));
        QVERIFY(requestsAfterCommand == std::vector<PositionKey>{startKey()});
        QCOMPARE(shownMoves(fixture.explorerVm), QStringList{QStringLiteral("e5")});
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestFileCommandsOnViews)
#include "test_file_commands_on_views.moc"
