/**
 * @file
 * Tests for domain::san() and domain::positionAfter().
 */

#include <optional>
#include <string>
#include <QtTest/QtTest>

#include "chess/board.h"
#include "chess/moves.h"
#include "support/positions.h"

using csrt::domain::FEN;
using csrt::domain::positionAfter;
using csrt::domain::PositionKey;
using csrt::domain::san;
using csrt::domain::UCIMove;

namespace {
    /** Returns a position in which a white pawn on e7 can promote, with Black's king on a8. */
    PositionKey promotionPosition() {
        return PositionKey(FEN("k7/4P3/8/8/8/8/8/4K3 w - - 0 1"));
    }

    /** Returns a position in which White can castle kingside, with nothing else near the king. */
    PositionKey castlingPosition() {
        return PositionKey(FEN("4k3/8/8/8/8/8/8/4K2R w K - 0 1"));
    }

    /** Returns the key of a FEN with a 16-square rank that the chess library rejects. */
    PositionKey rejectedPosition() {
        return PositionKey(
            FEN("rnbqkbnr/pppppppp/44444444/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq - 0 1"));
    }
} // namespace

namespace csrt::test {
    /**
     * Tests the notation and resulting position of legal moves, and the empty results for
     * illegal moves and positions the chess library rejects.
     */
    class TestMoves : public QObject {
        Q_OBJECT
    private slots:
        void pawnAndPieceMoves();
        void castling();
        void promotion();
        void illegalMoveHasNoSan();
        void rejectedFenHasNoSan();
        void positionAfterPawnMove();
        void positionAfterCastling();
        void positionAfterPromotion();
        void illegalMoveHasNoPositionAfter();
        void rejectedFenHasNoPositionAfter();
        void incompletePositionHasNoMoves();
        void pawnOnPromotionRankCannotMove();
        void rejectsNoncanonicalSpecialMoves();
        void transpositionsHaveEqualKeys();
        void keepsLegalEnPassantTarget();
        void dropsPinnedEnPassantTarget();
    };

    /** From the starting position, e2e4 is written e4 and g1f3 is written Nf3. */
    void TestMoves::pawnAndPieceMoves() {
        const PositionKey start(FEN::startingPosition());
        QCOMPARE(san(start, UCIMove("e2e4")), std::optional<std::string>("e4"));
        QCOMPARE(san(start, UCIMove("g1f3")), std::optional<std::string>("Nf3"));
    }

    /** Castling kingside, given as the king's two-square move e1g1, is written O-O. */
    void TestMoves::castling() {
        QCOMPARE(san(castlingPosition(), UCIMove("e1g1")), std::optional<std::string>("O-O"));
    }

    /**
     * Promoting to a queen on e8 is written e8=Q+, the queen checking Black's king on a8 along the
     * eighth rank.
     */
    void TestMoves::promotion() {
        QCOMPARE(san(promotionPosition(), UCIMove("e7e8q")), std::optional<std::string>("e8=Q+"));
    }

    /**
     * A move that isn't legal in the position has no notation: e2e5 from the starting position,
     * and e7e5, a move for the side not to move.
     */
    void TestMoves::illegalMoveHasNoSan() {
        const PositionKey start(FEN::startingPosition());
        QVERIFY(!san(start, UCIMove("e2e5")).has_value());
        QVERIFY(!san(start, UCIMove("e7e5")).has_value());
    }

    /**
     * A FEN that passes FEN's own format check but that the chess library rejects, here one with
     * a rank of 16 squares, gives no notation.
     */
    void TestMoves::rejectedFenHasNoSan() {
        QVERIFY(!san(rejectedPosition(), UCIMove("e7e5")).has_value());
    }

    /** From the starting position, e2e4 yields the key after 1. e4. */
    void TestMoves::positionAfterPawnMove() {
        const auto result = positionAfter(PositionKey(FEN::startingPosition()), UCIMove("e2e4"));
        QCOMPARE(result, std::optional<PositionKey>(PositionKey(afterE4())));
    }

    /** Castling kingside puts the king on g1 and the rook on f1 and clears castling rights. */
    void TestMoves::positionAfterCastling() {
        const PositionKey expected(FEN("4k3/8/8/8/8/8/8/5RK1 b - - 1 1"));
        QCOMPARE(positionAfter(castlingPosition(), UCIMove("e1g1")), std::optional(expected));
    }

    /** Promoting with e7e8q leaves a white queen on e8. */
    void TestMoves::positionAfterPromotion() {
        const PositionKey expected(FEN("k3Q3/8/8/8/8/8/8/4K3 b - - 0 1"));
        QCOMPARE(positionAfter(promotionPosition(), UCIMove("e7e8q")), std::optional(expected));
    }

    /** An illegal move or a move by the wrong side yields no position. */
    void TestMoves::illegalMoveHasNoPositionAfter() {
        const PositionKey start(FEN::startingPosition());
        QVERIFY(!positionAfter(start, UCIMove("e2e5")).has_value());
        QVERIFY(!positionAfter(start, UCIMove("e7e5")).has_value());
    }

    /** A key built from a FEN the chess library rejects yields no position after a move. */
    void TestMoves::rejectedFenHasNoPositionAfter() {
        QVERIFY(!positionAfter(rejectedPosition(), UCIMove("e7e5")).has_value());
    }

    /** An incomplete board diagram yields neither notation nor a resulting position. */
    void TestMoves::incompletePositionHasNoMoves() {
        const PositionKey empty(FEN::emptyBoard());
        const UCIMove move("e2e4");
        QVERIFY(!san(empty, move).has_value());
        QVERIFY(!positionAfter(empty, move).has_value());
    }

    /** A pawn already on its promotion rank in an invalid diagram has no move. */
    void TestMoves::pawnOnPromotionRankCannotMove() {
        const PositionKey position(FEN("1P5k/8/8/8/8/8/8/4K3 w - - 0 1"));
        const UCIMove move("b8b7");
        QVERIFY(!san(position, move).has_value());
        QVERIFY(!positionAfter(position, move).has_value());
    }

    /** A castling alias and an en passant move with a promotion suffix are refused. */
    void TestMoves::rejectsNoncanonicalSpecialMoves() {
        const auto castle = castlingPosition();
        const UCIMove castlingAlias("e1e3");
        QVERIFY(!san(castle, castlingAlias).has_value());
        QVERIFY(!positionAfter(castle, castlingAlias).has_value());

        const PositionKey enPassant(FEN("k7/8/8/3pP3/8/8/8/4K3 w - d6 0 2"));
        const UCIMove enPassantWithPromotion("e5d6q");
        QVERIFY(!san(enPassant, enPassantWithPromotion).has_value());
        QVERIFY(!positionAfter(enPassant, enPassantWithPromotion).has_value());
    }

    /** Both move orders reach the same key when the final pawn push gives no en passant capture. */
    void TestMoves::transpositionsHaveEqualKeys() {
        const PositionKey start(FEN::startingPosition());
        const auto afterNf3 = positionAfter(start, UCIMove("g1f3"));
        QVERIFY(afterNf3.has_value());
        const auto afterNf3E5 = positionAfter(*afterNf3, UCIMove("e7e5"));
        QVERIFY(afterNf3E5.has_value());
        const auto afterE4E5 = positionAfter(PositionKey(afterE4()), UCIMove("e7e5"));
        QVERIFY(afterE4E5.has_value());

        const auto pawnLast = positionAfter(*afterNf3E5, UCIMove("e2e4"));
        QVERIFY(pawnLast.has_value());
        QCOMPARE(pawnLast, positionAfter(*afterE4E5, UCIMove("g1f3")));
    }

    /** The key after d7d5 retains d6 and allows White's en passant capture. */
    void TestMoves::keepsLegalEnPassantTarget() {
        const PositionKey start(FEN("k7/3p4/8/4P3/8/8/8/4K3 b - - 0 1"));
        const PositionKey expected(FEN("k7/8/8/3pP3/8/8/8/4K3 w - d6 0 2"));
        QCOMPARE(positionAfter(start, UCIMove("d7d5")), std::optional(expected));
        const UCIMove capture("e5d6");
        const PositionKey afterCapture(FEN("k7/8/3P4/8/8/8/8/4K3 b - - 0 2"));
        QCOMPARE(san(expected, capture), std::optional<std::string>("exd6"));
        QCOMPARE(positionAfter(expected, capture), std::optional(afterCapture));
    }

    /** Both move paths omit d6 when d7d5 leaves White's pawn pinned on the e-file. */
    void TestMoves::dropsPinnedEnPassantTarget() {
        const FEN start("k3r3/3p4/8/4P3/8/8/8/4K3 b - - 0 1");
        const PositionKey expected(FEN("k3r3/8/8/3pP3/8/8/8/4K3 w - - 0 2"));
        const UCIMove move("d7d5");
        QCOMPARE(positionAfter(PositionKey(start), move), std::optional(expected));

        domain::Board board;
        QVERIFY(board.setFen(start));
        QVERIFY(board.playMove(move));
        QCOMPARE(PositionKey(board.fen()), expected);
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestMoves)
#include "test_moves.moc"
