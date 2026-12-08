/**
 * @file
 * Tests for domain::Square, over all 64 squares.
 */

#include <cstddef>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <QtTest/QtTest>

#include "notation/square.h"

using csrt::domain::Square;

// The constructors work at compile time, so a constexpr square with a bad name fails to build.
static_assert(Square("e4").index() == 28);

namespace csrt::test {
    /**
     * Tests of domain::Square: converting between its file and rank, index and name, refusing
     * squares off the board, and ordering and hashing squares.
     */
    class TestSquare : public QObject {
        Q_OBJECT
    private slots:
        void fileAndRankGiveIndex();
        void nameRoundTrips();
        void offBoardFileRankThrows_data();
        void offBoardFileRankThrows();
        void offBoardIndexThrows_data();
        void offBoardIndexThrows();
        void invalidNameThrows_data();
        void invalidNameThrows();
        void orderFollowsIndex();
        void squareHashesDiffer();
    };

    /**
     * A square made from its file and rank, both counted from 0, has the index rank * 8 + file,
     * and the square made from that index has the same file and rank.
     */
    void TestSquare::fileAndRankGiveIndex() {
        for (int rank = 0; rank < domain::RANK_COUNT; rank++) {
            for (int file = 0; file < domain::FILE_COUNT; file++) {
                const Square square(file, rank);
                QCOMPARE(square.index(), (rank * 8) + file);
                const Square fromIndex = Square::fromIndex(square.index());
                QCOMPARE(fromIndex.file(), file);
                QCOMPARE(fromIndex.rank(), rank);
            }
        }
    }

    /**
     * Every square's name makes the same square again, and the names read files from `a` and
     * ranks from `1`: a1 is index 0, h8 is index 63, and e4 is file 4, rank 3.
     */
    void TestSquare::nameRoundTrips() {
        for (int index = 0; index < domain::SQUARE_COUNT; index++) {
            const Square square = Square::fromIndex(index);
            QVERIFY2(Square(square.name()) == square, square.name().c_str());
        }
        QCOMPARE(Square("a1").index(), 0);
        QCOMPARE(Square("h8").index(), 63);
        QCOMPARE(Square("e4").file(), 4);
        QCOMPARE(Square("e4").rank(), 3);
        QCOMPARE(Square(4, 3).name(), std::string("e4"));
    }

    /** Files and ranks just off each edge of the board. */
    void TestSquare::offBoardFileRankThrows_data() {
        QTest::addColumn<int>("file");
        QTest::addColumn<int>("rank");

        QTest::newRow("file below a") << -1 << 0;
        QTest::newRow("file above h") << 8 << 0;
        QTest::newRow("rank below 1") << 0 << -1;
        QTest::newRow("rank above 8") << 0 << 8;
    }

    /** Creating a square from a file and rank off the board throws std::invalid_argument. */
    void TestSquare::offBoardFileRankThrows() {
        QFETCH(int, file);
        QFETCH(int, rank);

        QVERIFY_THROWS_EXCEPTION(std::invalid_argument, Square(file, rank));
    }

    /** Indexes just outside 0 to 63. */
    void TestSquare::offBoardIndexThrows_data() {
        QTest::addColumn<int>("index");

        QTest::newRow("below a1") << -1;
        QTest::newRow("above h8") << 64;
    }

    /** Creating a square from an index outside 0 to 63 throws std::invalid_argument. */
    void TestSquare::offBoardIndexThrows() {
        QFETCH(int, index);

        QVERIFY_THROWS_EXCEPTION(std::invalid_argument, (void) Square::fromIndex(index));
    }

    /** Texts that break the square-name format in one way each. */
    void TestSquare::invalidNameThrows_data() {
        QTest::addColumn<QString>("name");

        QTest::newRow("empty") << "";
        QTest::newRow("file only") << "e";
        QTest::newRow("file off the board") << "i1";
        QTest::newRow("rank 0") << "a0";
        QTest::newRow("rank 9") << "a9";
        QTest::newRow("upper-case file") << "E4";
        QTest::newRow("trailing space") << "e4 ";
    }

    /** A malformed name fails isValid(), and creating a square from it throws. */
    void TestSquare::invalidNameThrows() {
        QFETCH(QString, name);

        const std::string text = name.toStdString();
        QVERIFY(!Square::isValid(text));
        QVERIFY_THROWS_EXCEPTION(std::invalid_argument, Square{text});
    }

    /** Squares are ordered by index: along the first rank, then up the board. */
    void TestSquare::orderFollowsIndex() {
        QVERIFY(Square("a1") < Square("b1"));
        QVERIFY(Square("b1") < Square("a2"));
        QVERIFY(Square("a2") < Square("h8"));
    }

    /** The 64 squares have 64 different hashes. */
    void TestSquare::squareHashesDiffer() {
        std::unordered_set<std::size_t> hashes;
        for (int index = 0; index < domain::SQUARE_COUNT; index++) {
            hashes.insert(std::hash<Square>{}(Square::fromIndex(index)));
        }
        QCOMPARE(hashes.size(), std::size_t(domain::SQUARE_COUNT));
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestSquare)
#include "test_square.moc"
