/**
 * @file
 * Tests for ui::BoardGraphicsView.
 */

#ifndef CHESSREPO_TEST_BOARD_GRAPHICS_VIEW_H
#define CHESSREPO_TEST_BOARD_GRAPHICS_VIEW_H

#include <QtTest/QtTest>

namespace csrt::test {
    /**
     * Tests of ui::BoardGraphicsView, alone and inside ui::BoardComponent: clicks and arrows,
     * scene items, and sizing. Each view runs offscreen on a real application::Session,
     * application::PlayOnBoard and presentation::BoardViewModel.
     */
    class TestBoardGraphicsView : public QObject {
        Q_OBJECT
    private slots:
        void leftClickReportsSquare();
        void flippedLeftClickReportsSquare();
        void rightDragReportsArrow();
        void rightClickSameSquareReportsNothing();
        void showsStartingPieces();
        void arrowAppearsAfterDraw();
        void itemRolesListedBottomToTop();
        void noScrollbarsAfterResize();
        void sizeHintIgnoresScene();
        void boardFillsViewportWithoutMargin();
        void componentKeepsBoardSquare();
    };
} // namespace csrt::test

#endif //CHESSREPO_TEST_BOARD_GRAPHICS_VIEW_H
