/**
 * @file
 * Tests for presentation::ExplorerViewModel, on a real session and use case over a fake explorer.
 */

#include <QtTest/QtTest>

#include "chess/board.h"
#include "session/session.h"
#include "support/fake_opening_explorer.h"
#include "usecases/explore_position.h"
#include "viewmodels/explorer_viewmodel.h"

using csrt::application::ExplorePosition;
using csrt::application::Session;
using csrt::domain::Board;
using csrt::domain::FEN;
using csrt::domain::MoveData;
using csrt::domain::PositionMoves;
using csrt::domain::PositionStats;
using csrt::domain::UCIMove;
using csrt::presentation::ExplorerTableModel;
using csrt::presentation::ExplorerViewModel;
using csrt::test::FakeOpeningExplorer;

namespace {
    /**
     * A session at the starting position, an explore-position use case over a fake explorer,
     * and the view model under test, which asks for the starting position as it is built.
     */
    struct Fixture {
        Session session;                           ///< Owns the position the view model explores.
        FakeOpeningExplorer explorer;              ///< Records requests; answers when told to.
        ExplorePosition explorePosition{explorer}; ///< The use case the view model asks through.
        ExplorerViewModel viewModel{explorePosition, session}; ///< The view model under test.

        /** Asks for the current position and answers with startPosition(). */
        void fillTable();
    };

    /** Returns the starting position with 100 games and two moves, e2e4 then d2d4. */
    PositionMoves startPosition() {
        return {
            FEN::startingPosition(),
            PositionStats{100, 40, 30, 30},
            {MoveData{UCIMove("e2e4"), PositionStats{60, 25, 20, 15}},
             MoveData{UCIMove("d2d4"), PositionStats{40, 15, 10, 15}}}};
    }

    void Fixture::fillTable() {
        viewModel.exploreCurrentFen();
        explorer.reply(startPosition());
    }

    /** Returns the FEN after @p move is played from the starting position, as a QString. */
    QString fenAfter(const UCIMove &move) {
        Board board;
        board.playMove(move);
        return QString::fromStdString(board.fen());
    }

    /** Returns the FEN of @p session's current position, as a QString. */
    QString fenOf(const Session &session) {
        return QString::fromStdString(session.board().fen());
    }

    /** Returns the summary text the view model shows for startPosition(). */
    QString startSummary() {
        return QStringLiteral("Games: 100\nWhite Wins: 40\nDraws: 30\nBlack Wins: 30");
    }
} // namespace

namespace csrt::test {
    /**
     * Tests of presentation::ExplorerViewModel: which positions it requests, its summary, and
     * the moves it plays. Each case uses a real application::Session and
     * application::ExplorePosition over a FakeOpeningExplorer.
     */
    class TestExplorerViewModel : public QObject {
        Q_OBJECT
    private slots:
        void startingPositionRequestedOnConstruction();
        void exploredPositionUpdatesSummary();
        void indexClickedPlaysMove();
        void positionChangeRequestsStatistics();
        void samePositionNotRequestedTwice();
        void clickOutsideRowsPlaysNothing();
    };

    /** Building the view model requests the starting position, once. */
    void TestExplorerViewModel::startingPositionRequestedOnConstruction() {
        const Fixture f;

        QCOMPARE(f.explorer.requests.size(), 1u);
        QCOMPARE(
            QString::fromStdString(f.explorer.requests.front()),
            QString::fromStdString(FEN::startingPosition()));
    }

    /**
     * A reply for the current position updates the summary text and emits
     * ExplorerViewModel::positionSummaryChanged() once.
     */
    void TestExplorerViewModel::exploredPositionUpdatesSummary() {
        Fixture f;
        const QSignalSpy summarySpy(&f.viewModel, &ExplorerViewModel::positionSummaryChanged);

        f.fillTable();

        QCOMPARE(f.viewModel.positionSummary(), startSummary());
        QCOMPARE(summarySpy.count(), 1);
    }

    /** Clicking a row of the table plays that row's move in the session. */
    void TestExplorerViewModel::indexClickedPlaysMove() {
        Fixture f;
        f.fillTable();

        f.viewModel.indexClicked(f.viewModel.tableModel()->index(0, ExplorerTableModel::MoveName));

        QCOMPARE(fenOf(f.session), fenAfter(UCIMove("e2e4")));
    }

    /** A change of the session's position requests statistics for the new FEN, once. */
    void TestExplorerViewModel::positionChangeRequestsStatistics() {
        Fixture f;

        const auto before = f.explorer.requests.size();

        f.session.playMove(UCIMove("e2e4"));

        QCOMPARE(f.explorer.requests.size(), before + 1);
        QCOMPARE(QString::fromStdString(f.explorer.requests.back()), fenOf(f.session));
    }

    /** A repeated Session::positionChanged() for the same FEN requests nothing more. */
    void TestExplorerViewModel::samePositionNotRequestedTwice() {
        Fixture f;
        f.session.playMove(UCIMove("e2e4"));
        const auto before = f.explorer.requests.size();

        emit f.session.positionChanged();

        QCOMPARE(f.explorer.requests.size(), before);
    }

    /** Clicking an invalid index leaves the session's position as it was. */
    void TestExplorerViewModel::clickOutsideRowsPlaysNothing() {
        Fixture f;
        f.fillTable();

        f.viewModel.indexClicked(QModelIndex());

        QCOMPARE(fenOf(f.session), QString::fromStdString(FEN::startingPosition()));
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestExplorerViewModel)
#include "test_explorer_viewmodel.moc"
