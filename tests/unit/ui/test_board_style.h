/**
 * @file
 * Tests for ui::BoardStyle.
 */

#ifndef CHESSREPO_TEST_BOARD_STYLE_H
#define CHESSREPO_TEST_BOARD_STYLE_H

#include <QtTest/QtTest>

namespace csrt::test {
    /** Tests of the defaults of ui::BoardStyle: piece resources and colours. */
    class TestBoardStyle : public QObject {
        Q_OBJECT
    private slots:
        void everyPieceHasAResource();
        void pieceResourcesKeepTheirPaths();
        void defaultArrowUsesDrawnColour();
        void labelsTakeTheOtherSquareColour();
    };
} // namespace csrt::test

#endif //CHESSREPO_TEST_BOARD_STYLE_H
