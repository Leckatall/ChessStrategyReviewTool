/**
 * @file
 * Tests for application::PlayOnBoard.
 */

#ifndef CHESSREPO_TEST_PLAY_ON_BOARD_H
#define CHESSREPO_TEST_PLAY_ON_BOARD_H

#include <QtTest/QtTest>

namespace csrt::test {
    class TestPlayOnBoard : public QObject {
        Q_OBJECT
    private slots:
        void piecesAtStart();
        void legalTargetsAtStart();
        void playLegalMove();
        void rejectIllegalMove();
        void undoAfterMove();
        void drawArrowAddsArrow();
        void drawDuplicateArrowIgnored();
        void drawSameSquareArrowIgnored();
        void moveClearsArrows();
        void moveWithoutArrowsEmitsNoArrowsChanged();
    };
} // namespace csrt::test

#endif //CHESSREPO_TEST_PLAY_ON_BOARD_H
