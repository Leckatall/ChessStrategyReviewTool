/**
 * @file
 * Tests for ui::SquareLayout.
 */

#ifndef CHESSREPO_TEST_SQUARE_LAYOUT_H
#define CHESSREPO_TEST_SQUARE_LAYOUT_H

#include <QtTest/QtTest>

namespace csrt::test {
    /** Tests of ui::SquareLayout: placing its one child as a centred square, and its size hint. */
    class TestSquareLayout : public QObject {
        Q_OBJECT
    private slots:
        void wideAreaCentresSquareHorizontally();
        void tallAreaCentresSquareVertically();
        void marginsAreKept();
        void sizeHintIsSquare();
        void secondItemReplacesFirst();
    };
} // namespace csrt::test

#endif //CHESSREPO_TEST_SQUARE_LAYOUT_H
