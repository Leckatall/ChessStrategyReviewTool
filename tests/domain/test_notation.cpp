/**
 * @file
 * Tests for domain::san().
 */

#include <optional>
#include <string>
#include <QtTest/QtTest>

#include "chess/notation.h"

using csrt::domain::FEN;
using csrt::domain::san;
using csrt::domain::UCIMove;

namespace {
    /** Returns a position in which a white pawn on e7 can promote, with Black's king on a8. */
    FEN promotionPosition() {
        return FEN("k7/4P3/8/8/8/8/8/4K3 w - - 0 1");
    }

    /** Returns a position in which White can castle kingside, with nothing else near the king. */
    FEN castlingPosition() {
        return FEN("4k3/8/8/8/8/8/8/4K2R w K - 0 1");
    }
} // namespace

namespace csrt::test {
    /**
     * Tests of domain::san(): the standard algebraic notation of ordinary moves, castling and
     * promotion, and no notation for an illegal move or a FEN the chess library rejects.
     */
    class TestNotation : public QObject {
        Q_OBJECT
    private slots:
        void pawnAndPieceMoves();
        void castling();
        void promotion();
        void illegalMoveHasNoSan();
        void rejectedFenHasNoSan();
    };

    /** From the starting position, e2e4 is written e4 and g1f3 is written Nf3. */
    void TestNotation::pawnAndPieceMoves() {
        QCOMPARE(san(FEN::startingPosition(), UCIMove("e2e4")), std::optional<std::string>("e4"));
        QCOMPARE(san(FEN::startingPosition(), UCIMove("g1f3")), std::optional<std::string>("Nf3"));
    }

    /** Castling kingside, given as the king's two-square move e1g1, is written O-O. */
    void TestNotation::castling() {
        QCOMPARE(san(castlingPosition(), UCIMove("e1g1")), std::optional<std::string>("O-O"));
    }

    /**
     * Promoting to a queen on e8 is written e8=Q+, the queen checking Black's king on a8 along the
     * eighth rank.
     */
    void TestNotation::promotion() {
        QCOMPARE(san(promotionPosition(), UCIMove("e7e8q")), std::optional<std::string>("e8=Q+"));
    }

    /**
     * A move that isn't legal in the position has no notation: e2e5 from the starting position,
     * and e7e5, a move for the side not to move.
     */
    void TestNotation::illegalMoveHasNoSan() {
        QVERIFY(!san(FEN::startingPosition(), UCIMove("e2e5")).has_value());
        QVERIFY(!san(FEN::startingPosition(), UCIMove("e7e5")).has_value());
    }

    /**
     * A FEN that passes FEN's own format check but that the chess library rejects, here one with
     * a rank of 16 squares, gives no notation.
     */
    void TestNotation::rejectedFenHasNoSan() {
        const FEN tooLongRank("rnbqkbnr/pppppppp/44444444/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq - 0 1");
        QVERIFY(!san(tooLongRank, UCIMove("e7e5")).has_value());
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestNotation)
#include "test_notation.moc"
