/**
 * @file
 * Tests for presentation::ExplorerTableModel.
 */

#ifndef CHESSREPO_TEST_EXPLORER_TABLE_MODEL_H
#define CHESSREPO_TEST_EXPLORER_TABLE_MODEL_H

#include <QtTest/QtTest>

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
} // namespace csrt::test

#endif //CHESSREPO_TEST_EXPLORER_TABLE_MODEL_H
