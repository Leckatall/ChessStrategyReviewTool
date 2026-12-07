/**
 * @file
 * Tests for ui::ExplorerComponent, on a real session, use case and view model over a fake
 * explorer.
 */

#include <QHeaderView>
#include <QLabel>
#include <QScrollBar>
#include <QtTest/QtTest>

#include "chess/board.h"
#include "explorer/explorer_component.h"
#include "explorer/explorer_table_view.h"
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
using csrt::ui::ExplorerComponent;
using csrt::ui::ExplorerTableView;

namespace {
    /** Returns the starting position with 100 games and two moves, e2e4 then d2d4. */
    PositionMoves startPosition() {
        return {
            FEN::startingPosition(),
            PositionStats{100, 40, 30, 30},
            {MoveData{UCIMove("e2e4"), PositionStats{60, 25, 20, 15}},
             MoveData{UCIMove("d2d4"), PositionStats{40, 15, 10, 15}}}};
    }

    /** A shown component on a real session, view model and use case over a fake explorer. */
    struct Fixture {
        Session session;                           ///< Owns the position the component explores.
        FakeOpeningExplorer explorer;              ///< Records requests; answers when told to.
        ExplorePosition explorePosition{explorer}; ///< The use case the view model asks through.
        ExplorerViewModel viewModel{explorePosition, session}; ///< The view model shown.
        ExplorerComponent component{&viewModel};               ///< The component under test.

        /** Resizes the component to 400x300 and shows it. */
        Fixture() {
            component.resize(400, 300);
            component.show();
        }

        /** Asks for the current position and answers with startPosition(). */
        void fillTable() {
            viewModel.exploreCurrentFen();
            explorer.reply(startPosition());
        }
    };

    /** Returns the FEN after @p move is played from the starting position, as a QString. */
    QString fenAfter(const UCIMove &move) {
        Board board;
        board.playMove(move);
        return QString::fromStdString(board.fen());
    }

    /** Returns the summary text shown for startPosition(). */
    QString startSummary() {
        return QStringLiteral("Games: 100\nWhite Wins: 40\nDraws: 30\nBlack Wins: 30");
    }
} // namespace

namespace csrt::test {
    /**
     * Tests of ui::ExplorerComponent: playing moves from the table, the summary label, and the
     * table's columns. Each component runs offscreen on a real application::Session and
     * presentation::ExplorerViewModel over a FakeOpeningExplorer.
     */
    class TestExplorerComponent : public QObject {
        Q_OBJECT
    private slots:
        void clickOnRowPlaysMove();
        void summaryLabelShowsExploredPosition();
        void startingPositionShownWithoutAMove();
        void winRatesColumnFillsWidth();
        void columnsNotResizableByDragging();
    };

    /** Clicking a row of the table with the mouse plays that row's move. */
    void TestExplorerComponent::clickOnRowPlaysMove() {
        Fixture f;
        QVERIFY(QTest::qWaitForWindowExposed(&f.component));
        f.fillTable();
        auto *view = f.component.findChild<ExplorerTableView *>();
        QVERIFY(view);
        const QModelIndex e4 = view->model()->index(0, ExplorerTableModel::MoveName);

        QTest::mouseClick(view->viewport(), Qt::LeftButton, {}, view->visualRect(e4).center());

        QCOMPARE(QString::fromStdString(f.session.board().fen()), fenAfter(UCIMove("e2e4")));
    }

    /** A reply for the current position shows the view model's summary in the label. */
    void TestExplorerComponent::summaryLabelShowsExploredPosition() {
        Fixture f;
        QVERIFY(QTest::qWaitForWindowExposed(&f.component));
        auto *label = f.component.findChild<QLabel *>();
        QVERIFY(label);

        f.fillTable();

        QCOMPARE(label->text(), f.viewModel.positionSummary());
        QCOMPARE(label->text(), startSummary());
    }

    /**
     * A reply to the request made at construction fills the table and the summary label, before
     * any move is played.
     */
    void TestExplorerComponent::startingPositionShownWithoutAMove() {
        Fixture f;
        QVERIFY(QTest::qWaitForWindowExposed(&f.component));
        auto *label = f.component.findChild<QLabel *>();
        QVERIFY(label);

        f.explorer.reply(startPosition());

        QCOMPARE(f.viewModel.tableModel()->rowCount(), 2);
        QCOMPARE(label->text(), startSummary());
    }

    /**
     * The header fills the viewport before and after resizing, with no horizontal scroll bar, and
     * the Win Rates column, taking the remaining width, is wider than the Move column.
     */
    void TestExplorerComponent::winRatesColumnFillsWidth() {
        Fixture f;
        QVERIFY(QTest::qWaitForWindowExposed(&f.component));
        f.fillTable();
        auto *view = f.component.findChild<ExplorerTableView *>();
        QVERIFY(view);
        const QHeaderView *header = view->horizontalHeader();

        QTRY_COMPARE(header->length(), view->viewport()->width());
        QVERIFY(
            header->sectionSize(ExplorerTableModel::Winrates) >
            header->sectionSize(ExplorerTableModel::MoveName));
        QVERIFY(!view->horizontalScrollBar()->isVisible());

        f.component.resize(700, 300);

        QTRY_COMPARE(header->length(), view->viewport()->width());
        QVERIFY(!view->horizontalScrollBar()->isVisible());
    }

    /** No column's width can be changed by dragging its header edge. */
    void TestExplorerComponent::columnsNotResizableByDragging() {
        Fixture f;
        QVERIFY(QTest::qWaitForWindowExposed(&f.component));
        f.fillTable();
        auto *view = f.component.findChild<ExplorerTableView *>();
        QVERIFY(view);
        const QHeaderView *header = view->horizontalHeader();

        for (int column = 0; column < header->count(); ++column) {
            QVERIFY2(
                header->sectionResizeMode(column) != QHeaderView::Interactive,
                qPrintable(QStringLiteral("column %1 can be dragged").arg(column)));
        }
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestExplorerComponent)
#include "test_explorer_component.moc"
