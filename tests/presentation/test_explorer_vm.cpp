/**
 * @file
 * Tests for presentation::ExplorerViewModel, on a real session, explorer session and use case
 * over a fake explorer.
 */

#include <QtTest/QtTest>

#include "explorer/explorer_vm.h"
#include "session/explorer_session.h"
#include "session/session.h"
#include "support/fake_opening_explorer.h"
#include "support/positions.h"
#include "usecases/explore_position.h"

using csrt::application::ExplorePosition;
using csrt::application::ExplorerSession;
using csrt::application::Session;
using csrt::domain::FEN;
using csrt::domain::UCIMove;
using csrt::presentation::ExplorerTableModel;
using csrt::presentation::ExplorerViewModel;
using csrt::test::FakeOpeningExplorer;
using csrt::test::startPosition;

namespace {
    /**
     * A session at the starting position, an explore-position use case over an explorer session
     * and a fake explorer, which asks for the starting position as it is built, and the view
     * model under test.
     */
    struct Fixture {
        Session session;                   ///< Owns the position explored.
        FakeOpeningExplorer explorer;      ///< Records requests; answers when told to.
        ExplorerSession results{explorer}; ///< Keeps the replies.
        ExplorePosition explorePosition{session, results}; ///< The use case the view model uses.
        ExplorerViewModel viewModel{explorePosition};      ///< The view model under test.

        /** Answers the use case's request for the starting position with startPosition(). */
        void fillTable() { explorer.reply(startPosition()); }
    };

    /** Returns the FEN of @p session's current position, as a QString. */
    QString fenOf(const Session &session) {
        return QString::fromStdString(session.board().fen().value());
    }
} // namespace

namespace csrt::test {
    /**
     * Tests of presentation::ExplorerViewModel: the results it shows and the moves it plays. Each
     * case uses a real application::Session, application::ExplorerSession and
     * application::ExplorePosition over a FakeOpeningExplorer.
     */
    class TestExplorerViewModel : public QObject {
        Q_OBJECT
    private slots:
        void exploredPositionUpdatesSummary();
        void showsResultPublishedBeforeConstruction();
        void indexClickedPlaysMove();
        void clickOutsideRowsPlaysNothing();
        void clickOnRowOfEarlierPositionRefused();
    };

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

    /**
     * A view model built after the current position's result was stored and published shows that
     * result, read through ExplorePosition::currentResult(), in the table and the summary,
     * without waiting for another reply.
     */
    void TestExplorerViewModel::showsResultPublishedBeforeConstruction() {
        Session session;
        FakeOpeningExplorer explorer;
        ExplorerSession results(explorer);
        ExplorePosition explorePosition(session, results);
        explorer.reply(startPosition());

        ExplorerViewModel viewModel(explorePosition);

        QCOMPARE(viewModel.tableModel()->rowCount(), 2);
        QCOMPARE(viewModel.positionSummary(), startSummary());
    }

    /** Clicking a row of the table plays that row's move in the session. */
    void TestExplorerViewModel::indexClickedPlaysMove() {
        Fixture f;
        f.fillTable();

        f.viewModel.indexClicked(f.viewModel.tableModel()->index(0, ExplorerTableModel::MoveName));

        QCOMPARE(fenOf(f.session), fenAfter(UCIMove("e2e4")));
    }

    /** Clicking an invalid index leaves the session's position as it was. */
    void TestExplorerViewModel::clickOutsideRowsPlaysNothing() {
        Fixture f;
        f.fillTable();

        f.viewModel.indexClicked(QModelIndex());

        QCOMPARE(fenOf(f.session), QString::fromStdString(FEN::startingPosition().value()));
    }

    /**
     * While the statistics of a new position are awaited, the table still lists the moves of the
     * previous one. Clicking one of them plays nothing: here White's e2e4 after 1. e4.
     */
    void TestExplorerViewModel::clickOnRowOfEarlierPositionRefused() {
        Fixture f;
        f.fillTable();
        QVERIFY(f.session.playMove(UCIMove("e2e4")));

        f.viewModel.indexClicked(f.viewModel.tableModel()->index(0, ExplorerTableModel::MoveName));

        QCOMPARE(fenOf(f.session), fenAfter(UCIMove("e2e4")));
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestExplorerViewModel)
#include "test_explorer_vm.moc"
