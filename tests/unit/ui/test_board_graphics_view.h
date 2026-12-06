/**
 * @file
 * Tests for ui::BoardGraphicsView.
 */

#ifndef CHESSREPO_TEST_BOARD_GRAPHICS_VIEW_H
#define CHESSREPO_TEST_BOARD_GRAPHICS_VIEW_H

#include <QtTest/QtTest>

namespace csrt::test {
    class TestBoardGraphicsView : public QObject {
        Q_OBJECT
    private slots:
        void leftClickReportsSquare();
        void flippedLeftClickReportsSquare();
        void rightDragReportsArrow();
        void rightClickSameSquareReportsNothing();
        void showsStartingPieces();
        void arrowAppearsAfterDraw();
        /**
         * ItemRole is listed bottom to top, as the scene stacks its items. Retire this test if an
         * item's Z value stops being its role's position in ItemRole.
         */
        void itemRolesListedBottomToTop();
        void noScrollbarsAfterResize();
        void sizeHintIgnoresScene();
        void boardFillsViewportWithoutMargin();
        void componentKeepsBoardSquare();
    };
} // namespace csrt::test

#endif //CHESSREPO_TEST_BOARD_GRAPHICS_VIEW_H
