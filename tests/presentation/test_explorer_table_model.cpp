/**
 * @file
 * Tests for presentation::ExplorerTableModel.
 */

#include <vector>
#include <QtTest/QtTest>

#include "models/explorer_table_model.h"

using csrt::domain::FEN;
using csrt::domain::MoveData;
using csrt::domain::PositionMoves;
using csrt::domain::PositionStats;
using csrt::domain::UCIMove;
using csrt::presentation::ExplorerTableModel;

namespace {
    /// The statistics of 1. e4 in startPosition(): 60 of its 100 games.
    const PositionStats E4_STATS{60, 25, 20, 15};
    /// The statistics of 1. d4 in startPosition(): 40 of its 100 games.
    const PositionStats D4_STATS{40, 15, 10, 15};

    /** Returns the starting position with 100 games and two moves, e2e4 then d2d4. */
    PositionMoves startPosition() {
        return {
            FEN::startingPosition(),
            PositionStats{100, 40, 30, 30},
            {MoveData{UCIMove("e2e4"), E4_STATS}, MoveData{UCIMove("d2d4"), D4_STATS}}};
    }

    /** Returns the text @p model displays at @p row in @p column. */
    QString display(const ExplorerTableModel &model, int row, ExplorerTableModel::Column column) {
        return model.data(model.index(row, column)).toString();
    }

    /**
     * Appends each move @p model emits with ExplorerTableModel::moveClicked() to @p clicked,
     * without needing a runtime metatype for UCIMove as a QSignalSpy would. @p clicked must
     * outlive @p model.
     */
    void recordClicks(ExplorerTableModel &model, std::vector<UCIMove> &clicked) {
        QObject::connect(
            &model,
            &ExplorerTableModel::moveClicked,
            &model,
            [&clicked](const UCIMove &move) { clicked.push_back(move); });
    }
} // namespace

namespace csrt::test {
    /** Tests of presentation::ExplorerTableModel: its columns, rows, roles, resets and clicks. */
    class TestExplorerTableModel : public QObject {
        Q_OBJECT
    private slots:
        void columnsAndHeaders();
        void emptyBeforeAnyPosition();
        void rowsFollowPosition();
        void winRatesUnderUserRole();
        void setPositionResetsOnce();
        void handleClickEmitsMoveForRow();
        void handleClickOutsideRowsEmitsNothing();
    };

    /** The model has three columns, headed Move, Popularity and Win Rates, in that order. */
    void TestExplorerTableModel::columnsAndHeaders() {
        const ExplorerTableModel model;

        QCOMPARE(model.columnCount(), 3);
        QCOMPARE(model.headerData(0, Qt::Horizontal).toString(), QString("Move"));
        QCOMPARE(model.headerData(1, Qt::Horizontal).toString(), QString("Popularity"));
        QCOMPARE(model.headerData(2, Qt::Horizontal).toString(), QString("Win Rates"));
    }

    /** The table has no rows before a position is set. */
    void TestExplorerTableModel::emptyBeforeAnyPosition() {
        const ExplorerTableModel model;

        QCOMPARE(model.rowCount(), 0);
    }

    /**
     * Setting a position gives one row per move, in the position's order, showing the move's
     * SAN and its share of the position's games as a percentage with two decimals.
     */
    void TestExplorerTableModel::rowsFollowPosition() {
        ExplorerTableModel model;

        model.setPosition(startPosition());

        QCOMPARE(model.rowCount(), 2);
        QCOMPARE(display(model, 0, ExplorerTableModel::MoveName), QString("e4"));
        QCOMPARE(display(model, 0, ExplorerTableModel::Popularity), QString("60.00%"));
        QCOMPARE(display(model, 1, ExplorerTableModel::MoveName), QString("d4"));
        QCOMPARE(display(model, 1, ExplorerTableModel::Popularity), QString("40.00%"));
    }

    /**
     * The win-rate cell holds the move's statistics under Qt::UserRole, for a delegate to draw,
     * and has no display text.
     */
    void TestExplorerTableModel::winRatesUnderUserRole() {
        ExplorerTableModel model;
        model.setPosition(startPosition());
        const QModelIndex cell = model.index(0, ExplorerTableModel::Winrates);

        QVERIFY(model.data(cell, Qt::UserRole).value<PositionStats>() == E4_STATS);
        QVERIFY(!model.data(cell, Qt::DisplayRole).isValid());
    }

    /** Setting a position emits one model reset and no dataChanged(). */
    void TestExplorerTableModel::setPositionResetsOnce() {
        ExplorerTableModel model;
        const QSignalSpy resetSpy(&model, &ExplorerTableModel::modelReset);
        const QSignalSpy dataChangedSpy(&model, &ExplorerTableModel::dataChanged);

        model.setPosition(startPosition());

        QCOMPARE(resetSpy.count(), 1);
        QCOMPARE(dataChangedSpy.count(), 0);
    }

    /** A click on a row emits that row's move once. */
    void TestExplorerTableModel::handleClickEmitsMoveForRow() {
        ExplorerTableModel model;
        model.setPosition(startPosition());
        std::vector<UCIMove> clicked;
        recordClicks(model, clicked);

        model.handleClick(model.index(1, ExplorerTableModel::MoveName));

        QCOMPARE(clicked.size(), 1u);
        QVERIFY(clicked.front() == UCIMove("d2d4"));
    }

    /** A click on an invalid index, or on a row past the last, emits nothing. */
    void TestExplorerTableModel::handleClickOutsideRowsEmitsNothing() {
        ExplorerTableModel model;
        model.setPosition(startPosition());
        std::vector<UCIMove> clicked;
        recordClicks(model, clicked);

        model.handleClick(QModelIndex());
        model.handleClick(model.index(5, ExplorerTableModel::MoveName));

        QVERIFY(clicked.empty());
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestExplorerTableModel)
#include "test_explorer_table_model.moc"
