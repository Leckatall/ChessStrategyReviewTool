/**
 * @file
 * Tests for presentation::BoardViewModel.
 */

#ifndef CHESSREPO_TEST_BOARD_VIEWMODEL_H
#define CHESSREPO_TEST_BOARD_VIEWMODEL_H

#include <QtTest/QtTest>

namespace csrt::test {
    /**
     * Tests of the click and arrow rules of presentation::BoardViewModel. Each case builds the
     * view model on a real application::Session and application::PlayOnBoard.
     */
    class TestBoardViewModel : public QObject {
        Q_OBJECT
    private slots:
        void clickOwnPieceSelects();
        void clickTargetPlaysMove();
        void clickSelectedDeselects();
        void clickOtherOwnPieceReselects();
        void clickEmptySquareClears();
        void clickOpponentPieceDoesNotSelect();
        void arrowDrawnIsStored();
        void undoClearsSelection();
    };
} // namespace csrt::test

#endif //CHESSREPO_TEST_BOARD_VIEWMODEL_H
