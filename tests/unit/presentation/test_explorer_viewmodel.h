/**
 * @file
 * Tests for presentation::ExplorerViewModel.
 */

#ifndef CHESSREPO_TEST_EXPLORER_VIEWMODEL_H
#define CHESSREPO_TEST_EXPLORER_VIEWMODEL_H

#include <QtTest/QtTest>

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
} // namespace csrt::test

#endif //CHESSREPO_TEST_EXPLORER_VIEWMODEL_H
