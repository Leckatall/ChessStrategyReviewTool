/**
 * @file
 * Tests for presentation::ExplorerViewModel.
 */

#ifndef CHESSREPO_TEST_EXPLORER_VIEWMODEL_H
#define CHESSREPO_TEST_EXPLORER_VIEWMODEL_H

#include <QtTest/QtTest>

namespace csrt::test {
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
} // namespace csrt::test

#endif //CHESSREPO_TEST_EXPLORER_VIEWMODEL_H
