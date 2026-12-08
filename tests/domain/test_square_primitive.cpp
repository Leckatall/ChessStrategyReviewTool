/**
 * @file
 * Tests for domain::Square and domain::Move, over all 64 squares and the null square.
 */

#include <QtTest/QtTest>

#include <unordered_set>
#include <vector>

#include "chess/primitives.h"
namespace csrt::test {
    namespace {
        /** Returns the 64 squares of the board followed by the null square. */
        std::vector<domain::Square> allSquaresAndNull() {
            std::vector<domain::Square> squares;
            for (int id = 0; id < domain::SQUARE_COUNT; id++) {
                squares.emplace_back(id);
            }
            squares.emplace_back();
            return squares;
        }
    } // namespace

    /**
     * Tests of domain::Square and domain::Move: converting between a square's index and its file
     * and rank, telling real squares from the null square, and hashing squares and moves.
     */
    class TestSquarePrimitive : public QObject {
        Q_OBJECT
    private slots:
        void idToRankFile();
        void rankFileToId();
        void realSquaresAreTrue();
        void nullSquareIsFalse();
        void squareHashesDiffer();
        void moveHashesDiffer();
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

    /** Every square made from its file and rank converts to true, a1 included. */
    void TestSquarePrimitive::realSquaresAreTrue() {
        for (int rank = 1; rank <= 8; rank++) {
            for (int file = 1; file <= 8; file++) {
                const domain::Square square(file, rank);
                QVERIFY2(static_cast<bool>(square), std::string(square).c_str());
            }
        }
    }

    /** A default-constructed square is the null square and converts to false. */
    void TestSquarePrimitive::nullSquareIsFalse() {
        const domain::Square square;
        QVERIFY(!static_cast<bool>(square));
    }

    /** The 64 squares and the null square have 65 different hashes. */
    void TestSquarePrimitive::squareHashesDiffer() {
        std::unordered_set<std::size_t> hashes;
        for (const auto &square : allSquaresAndNull()) {
            hashes.insert(std::hash<domain::Square>{}(square));
        }
        QCOMPARE(hashes.size(), std::size_t(domain::SQUARE_COUNT + 1));
    }

    /**
     * Every move between two of the 65 squares (the board's and the null square) has its own
     * hash, so a move and its reverse, such as e2e4 and e4e2, differ.
     */
    void TestSquarePrimitive::moveHashesDiffer() {
        const auto squares = allSquaresAndNull();
        std::unordered_set<std::size_t> hashes;
        for (const auto &from : squares) {
            for (const auto &to : squares) {
                hashes.insert(std::hash<domain::Move>{}(domain::Move(from, to)));
            }
        }
        QCOMPARE(hashes.size(), squares.size() * squares.size());
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestSquarePrimitive)
#include "test_square_primitive.moc"
