/**
 * @file
 * Tests for presentation::ExplorerViewModel, on a real session and use case over a fake explorer.
 */

#include "test_explorer_viewmodel.h"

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
    // A session, an explore-position use case over a fake explorer, and the view model under test.
    struct Fixture {
        Session session;
        FakeOpeningExplorer explorer;
        ExplorePosition explorePosition{explorer};
        ExplorerViewModel viewModel{explorePosition, session};

        // Asks for the current position and answers with startPosition().
        void fillTable();
    };

    // The starting position, with two moves.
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

    QString fenAfter(const UCIMove &move) {
        Board board;
        board.playMove(move);
        return QString::fromStdString(board.fen());
    }

    QString fenOf(const Session &session) {
        return QString::fromStdString(session.board().fen());
    }

    QString startSummary() {
        return QStringLiteral("Games: 100\nWhite Wins: 40\nDraws: 30\nBlack Wins: 30");
    }
} // namespace

namespace csrt::test {
    void TestExplorerViewModel::startingPositionRequestedOnConstruction() {
        const Fixture f;

        QCOMPARE(f.explorer.requests.size(), 1u);
        QCOMPARE(
            QString::fromStdString(f.explorer.requests.front()),
            QString::fromStdString(FEN::startingPosition()));
    }

    void TestExplorerViewModel::exploredPositionUpdatesSummary() {
        Fixture f;
        const QSignalSpy summarySpy(&f.viewModel, &ExplorerViewModel::positionSummaryChanged);

        f.fillTable();

        QCOMPARE(f.viewModel.positionSummary(), startSummary());
        QCOMPARE(summarySpy.count(), 1);
    }

    void TestExplorerViewModel::indexClickedPlaysMove() {
        Fixture f;
        f.fillTable();

        f.viewModel.indexClicked(f.viewModel.tableModel()->index(0, ExplorerTableModel::MoveName));

        QCOMPARE(fenOf(f.session), fenAfter(UCIMove("e2e4")));
    }

    void TestExplorerViewModel::positionChangeRequestsStatistics() {
        Fixture f;

        const auto before = f.explorer.requests.size();

        f.session.playMove(UCIMove("e2e4"));

        QCOMPARE(f.explorer.requests.size(), before + 1);
        QCOMPARE(QString::fromStdString(f.explorer.requests.back()), fenOf(f.session));
    }

    void TestExplorerViewModel::samePositionNotRequestedTwice() {
        Fixture f;
        f.session.playMove(UCIMove("e2e4"));
        const auto before = f.explorer.requests.size();

        emit f.session.positionChanged();

        QCOMPARE(f.explorer.requests.size(), before);
    }

    void TestExplorerViewModel::clickOutsideRowsPlaysNothing() {
        Fixture f;
        f.fillTable();

        f.viewModel.indexClicked(QModelIndex());

        QCOMPARE(fenOf(f.session), QString::fromStdString(FEN::startingPosition()));
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestExplorerViewModel)
