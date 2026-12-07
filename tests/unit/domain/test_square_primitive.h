/**
 * @file
 * Tests for domain::Square.
 */

#ifndef CHESSREPO_TEST_SQUARE_PRIMITIVE_H
#define CHESSREPO_TEST_SQUARE_PRIMITIVE_H

#include <QtTest/QtTest>

namespace csrt::test {
    /** Tests of domain::Square: converting between a square's index and its file and rank. */
    class TestSqaurePrimitive : public QObject {
        Q_OBJECT
    private slots:
        void idToRankFile();
        void rankFileToId();
    };
} // namespace csrt::test

#endif //CHESSREPO_TEST_SQUARE_PRIMITIVE_H
