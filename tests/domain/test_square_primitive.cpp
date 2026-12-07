/**
 * @file
 * Tests for domain::Square, over all 64 squares.
 */

#include <QtTest/QtTest>

#include "chess/primitives.h"
namespace csrt::test {
    /** Tests of domain::Square: converting between a square's index and its file and rank. */
    class TestSquarePrimitive : public QObject {
        Q_OBJECT
    private slots:
        void idToRankFile();
        void rankFileToId();
    };

    /**
     * A square made from its index, 8 * rank + file counting both from 0 (a1 = 0, h8 = 63), has
     * the file and rank that the index encodes, counted from 1.
     */
    void TestSquarePrimitive::idToRankFile() {
        for (int rank = 0; rank < 8; rank++) {
            for (int file = 0; file < 8; file++) {
                domain::Square square((rank * 8) + file);
                QCOMPARE(square.file(), file + 1);
                QCOMPARE(square.rank(), rank + 1);
            }
        }
    }

    /**
     * A square made from its file and rank, counted from 1, has the index 8 * rank + file, both
     * counted from 0.
     */
    void TestSquarePrimitive::rankFileToId() {
        for (int rank = 0; rank < 8; rank++) {
            for (int file = 0; file < 8; file++) {
                domain::Square square(file + 1, rank + 1);
                QCOMPARE(square.mId, (rank * 8) + file);
            }
        }
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestSquarePrimitive)
#include "test_square_primitive.moc"
