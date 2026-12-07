/**
 * @file
 * Tests for presentation::ExplorerTableModel.
 */

#include "test_explorer_table_model.h"

#include <vector>

#include "models/explorer_table_model.h"

using csrt::domain::FEN;
using csrt::domain::MoveData;
using csrt::domain::PositionMoves;
using csrt::domain::PositionStats;
using csrt::domain::UCIMove;
using csrt::presentation::ExplorerTableModel;

namespace {
    const PositionStats E4_STATS{60, 25, 20, 15};
    const PositionStats D4_STATS{40, 15, 10, 15};

    // The starting position, with two moves.
    PositionMoves startPosition() {
        return {
            FEN::startingPosition(),
            PositionStats{100, 40, 30, 30},
            {MoveData{UCIMove("e2e4"), E4_STATS}, MoveData{UCIMove("d2d4"), D4_STATS}}};
    }

    QString display(const ExplorerTableModel &model, int row, ExplorerTableModel::Column column) {
        return model.data(model.index(row, column)).toString();
    }

    // Records each move the model emits, without needing a runtime metatype for UCIMove.
    void recordClicks(ExplorerTableModel &model, std::vector<UCIMove> &clicked) {
        QObject::connect(
            &model,
            &ExplorerTableModel::moveClicked,
            &model,
            [&clicked](const UCIMove &move) { clicked.push_back(move); });
    }
} // namespace

namespace csrt::test {
    void TestExplorerTableModel::columnsAndHeaders() {
        const ExplorerTableModel model;

        QCOMPARE(model.columnCount(), 3);
        QCOMPARE(model.headerData(0, Qt::Horizontal).toString(), QString("Move"));
        QCOMPARE(model.headerData(1, Qt::Horizontal).toString(), QString("Popularity"));
        QCOMPARE(model.headerData(2, Qt::Horizontal).toString(), QString("Win Rates"));
    }

    void TestExplorerTableModel::emptyBeforeAnyPosition() {
        const ExplorerTableModel model;

        QCOMPARE(model.rowCount(), 0);
    }

    void TestExplorerTableModel::rowsFollowPosition() {
        ExplorerTableModel model;

        model.setPosition(startPosition());

        QCOMPARE(model.rowCount(), 2);
        QCOMPARE(display(model, 0, ExplorerTableModel::MoveName), QString("e4"));
        QCOMPARE(display(model, 0, ExplorerTableModel::Popularity), QString("60.00%"));
        QCOMPARE(display(model, 1, ExplorerTableModel::MoveName), QString("d4"));
        QCOMPARE(display(model, 1, ExplorerTableModel::Popularity), QString("40.00%"));
    }

    void TestExplorerTableModel::winRatesUnderUserRole() {
        ExplorerTableModel model;
        model.setPosition(startPosition());
        const QModelIndex cell = model.index(0, ExplorerTableModel::Winrates);

        QVERIFY(model.data(cell, Qt::UserRole).value<PositionStats>() == E4_STATS);
        QVERIFY(!model.data(cell, Qt::DisplayRole).isValid());
    }

    void TestExplorerTableModel::setPositionResetsOnce() {
        ExplorerTableModel model;
        const QSignalSpy resetSpy(&model, &ExplorerTableModel::modelReset);
        const QSignalSpy dataChangedSpy(&model, &ExplorerTableModel::dataChanged);

        model.setPosition(startPosition());

        QCOMPARE(resetSpy.count(), 1);
        QCOMPARE(dataChangedSpy.count(), 0);
    }

    void TestExplorerTableModel::handleClickEmitsMoveForRow() {
        ExplorerTableModel model;
        model.setPosition(startPosition());
        std::vector<UCIMove> clicked;
        recordClicks(model, clicked);

        model.handleClick(model.index(1, ExplorerTableModel::MoveName));

        QCOMPARE(clicked.size(), 1u);
        QVERIFY(clicked.front() == UCIMove("d2d4"));
    }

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
