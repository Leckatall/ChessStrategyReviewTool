/**
 * @file
 * Tests for domain::Board.
 */

#include <unordered_set>
#include <vector>
#include <QtTest/QtTest>

#include "chess/board.h"
#include "support/positions.h"
#include "support/squares.h"

using csrt::domain::Board;
using csrt::domain::FEN;
using csrt::domain::Square;
using csrt::domain::UCIMove;

namespace {
    /** Returns the FEN of @p board's position, as a QString for QCOMPARE. */
    QString fenOf(const Board &board) {
        return QString::fromStdString(board.fen().value());
    }

    /** Returns a position with a white pawn on e7 that can promote on the empty e8. */
    FEN promotionPosition() {
        return FEN("k7/4P3/8/8/8/8/8/4K3 w - - 0 1");
    }

    /** Returns a position in which White can castle kingside, with nothing else near the king. */
    FEN castlingPosition() {
        return FEN("4k3/8/8/8/8/8/8/4K2R w K - 0 1");
    }

    /**
     * Checks that @p board refuses @p move, leaving its position and move history as they were.
     */
    void verifyRefused(Board &board, const UCIMove &move) {
        const QString before = fenOf(board);
        const auto historySize = board.history().size();

        QVERIFY2(!board.playMove(move), move.value().c_str());

        QCOMPARE(fenOf(board), before);
        QCOMPARE(board.history().size(), historySize);
    }
} // namespace

namespace csrt::test {
    /**
     * Tests of domain::Board: legal targets and moves, playing and undoing moves, refusing
     * illegal ones, and loading a FEN.
     */
    class TestBoard : public QObject {
        Q_OBJECT
    private slots:
        void startingPositionHas32Pieces();
        void legalTargetsFromE2();
        void noTargetsForOpponentPiece();
        void playAndUndoRestoresPosition();
        void setFenLoadsPosition();
        void setFenFailureKeepsPosition();
        void illegalMovesRefused();
        void moveOfSideNotToMoveRefused();
        void promotionNeedsPiece();
        void castlingInUciPlayed();
        void castlingFoundByRookSquare();
        void promotionsFoundBetweenSquares();
        void noMovesBetweenUnrelatedSquares();
        void historyListsMovesInOrder();
        void historyRecordsSpecialMovesInUci();
    };

    /** The starting position has 32 pieces. */
    void TestBoard::startingPositionHas32Pieces() {
        const Board board;

        QCOMPARE(board.allPieces().size(), 32u);
    }

    /** The pawn on e2 can move to e3 and e4, and nowhere else. */
    void TestBoard::legalTargetsFromE2() {
        const Board board;

        QVERIFY(board.legalTargetsFrom(E2) == (std::unordered_set<Square>{E3, E4}));
    }

    /** A piece of the side not to move, the pawn on e7 at the start, has no targets. */
    void TestBoard::noTargetsForOpponentPiece() {
        const Board board;

        QVERIFY(board.legalTargetsFrom(E7).empty());
    }

    /** Playing a move changes the FEN, and undoing it restores the FEN. */
    void TestBoard::playAndUndoRestoresPosition() {
        Board board;
        const QString start = fenOf(board);

        QVERIFY(board.playMove(UCIMove("e2e4")));
        QVERIFY(fenOf(board) != start);

        QVERIFY(board.undoLastMove());
        QCOMPARE(fenOf(board), start);
    }

    /** Loading a FEN sets the position and its legal moves, and empties the move history. */
    void TestBoard::setFenLoadsPosition() {
        Board board;

        QVERIFY(board.setFen(afterE4()));

        QCOMPARE(fenOf(board), QString::fromStdString(afterE4().value()));
        QVERIFY(board.legalTargetsFrom(E7) == (std::unordered_set<Square>{E6, E5}));
        QVERIFY(board.history().empty());
    }

    /**
     * A FEN that the library rejects leaves the position, move history and legal moves unchanged,
     * and the earlier move can still be undone. The FEN has a rank of 16 squares, which passes
     * FEN::isValid() but not the library.
     */
    void TestBoard::setFenFailureKeepsPosition() {
        Board board;
        QVERIFY(board.playMove(UCIMove("e2e4")));
        const QString before = fenOf(board);
        const auto historySize = board.history().size();

        // A rank of 16 squares passes FEN::isValid's regex, but the library rejects it.
        const FEN tooLongRank("rnbqkbnr/pppppppp/44444444/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq - 0 1");
        QVERIFY(!board.setFen(tooLongRank));

        QCOMPARE(fenOf(board), before);
        QCOMPARE(board.history().size(), historySize);
        QVERIFY(board.legalTargetsFrom(E7) == (std::unordered_set<Square>{E6, E5}));
        // The move played before the failed call can still be taken back.
        QVERIFY(board.undoLastMove());
        QCOMPARE(fenOf(board), QString::fromStdString(FEN::startingPosition().value()));
    }

    /**
     * Moves of the side to move that break the rules are refused from the starting position: a
     * pawn moving three squares (e2e5), a knight moving in a line (g1g3) and a bishop passing its
     * own pawn (f1c4).
     */
    void TestBoard::illegalMovesRefused() {
        Board board;

        verifyRefused(board, UCIMove("e2e5"));
        verifyRefused(board, UCIMove("g1g3"));
        verifyRefused(board, UCIMove("f1c4"));
    }

    /**
     * A move by the side not to move, White's d2d4 after 1. e4, is refused. It is what a click on
     * an explorer row left over from the previous position asks for.
     */
    void TestBoard::moveOfSideNotToMoveRefused() {
        Board board;
        QVERIFY(board.playMove(UCIMove("e2e4")));

        verifyRefused(board, UCIMove("d2d4"));
    }

    /**
     * A pawn moving to the last rank is refused without a promotion piece, and with one becomes
     * that piece.
     */
    void TestBoard::promotionNeedsPiece() {
        Board board;
        QVERIFY(board.setFen(promotionPosition()));

        verifyRefused(board, UCIMove("e7e8"));

        QVERIFY(board.playMove(UCIMove("e7e8q")));
        QCOMPARE(board.pieceAt(E8), csrt::domain::PieceType::WhiteQueen);
        QCOMPARE(board.pieceAt(E7), csrt::domain::PieceType::None);
    }

    /** Castling written in UCI as the king's two-square move, e1g1, castles. */
    void TestBoard::castlingInUciPlayed() {
        Board board;
        QVERIFY(board.setFen(castlingPosition()));

        QVERIFY(board.playMove(UCIMove("e1g1")));

        QCOMPARE(board.pieceAt(G1), csrt::domain::PieceType::WhiteKing);
        QCOMPARE(board.pieceAt(F1), csrt::domain::PieceType::WhiteRook);
        QCOMPARE(board.pieceAt(H1), csrt::domain::PieceType::None);
    }

    /**
     * The king's target for castling is its own rook's square, and the legal move between the
     * king and that square is castling in UCI, e1g1.
     */
    void TestBoard::castlingFoundByRookSquare() {
        Board board;
        QVERIFY(board.setFen(castlingPosition()));

        QVERIFY(board.legalTargetsFrom(E1).contains(H1));
        QVERIFY(board.legalMovesBetween(E1, H1) == std::vector<UCIMove>{UCIMove("e1g1")});
    }

    /** A pawn reaching the last rank has one legal move per promotion piece. */
    void TestBoard::promotionsFoundBetweenSquares() {
        Board board;
        QVERIFY(board.setFen(promotionPosition()));

        const auto moves = board.legalMovesBetween(E7, E8);

        const std::unordered_set<UCIMove> found(moves.begin(), moves.end());
        QCOMPARE(moves.size(), 4u);
        QVERIFY(
            found ==
            (std::unordered_set<
                UCIMove>{UCIMove("e7e8q"), UCIMove("e7e8r"), UCIMove("e7e8b"), UCIMove("e7e8n")}));
    }

    /** No legal move joins an empty square to another, or a piece to a square it can't reach. */
    void TestBoard::noMovesBetweenUnrelatedSquares() {
        const Board board;

        QVERIFY(board.legalMovesBetween(E3, E4).empty());
        QVERIFY(board.legalMovesBetween(E2, E5).empty());
    }

    /**
     * The history lists the moves played in UCI, oldest first, and undoing a move removes the
     * latest one.
     */
    void TestBoard::historyListsMovesInOrder() {
        Board board;
        QVERIFY(board.playMove(UCIMove("e2e4")));
        QVERIFY(board.playMove(UCIMove("e7e5")));

        QVERIFY(board.history() == (std::vector<UCIMove>{UCIMove("e2e4"), UCIMove("e7e5")}));

        QVERIFY(board.undoLastMove());
        QVERIFY(board.history() == std::vector<UCIMove>{UCIMove("e2e4")});
    }

    /**
     * Castling is recorded as the king's two-square move (e1g1) and a promotion with its piece
     * (e7e8q), and undoing either restores the position before it.
     */
    void TestBoard::historyRecordsSpecialMovesInUci() {
        Board board;
        QVERIFY(board.setFen(castlingPosition()));
        const QString beforeCastling = fenOf(board);

        QVERIFY(board.playMove(UCIMove("e1g1")));
        QVERIFY(board.history() == std::vector<UCIMove>{UCIMove("e1g1")});
        QVERIFY(board.undoLastMove());
        QCOMPARE(fenOf(board), beforeCastling);

        QVERIFY(board.setFen(promotionPosition()));
        const QString beforePromotion = fenOf(board);

        QVERIFY(board.playMove(UCIMove("e7e8q")));
        QVERIFY(board.history() == std::vector<UCIMove>{UCIMove("e7e8q")});
        QVERIFY(board.undoLastMove());
        QCOMPARE(fenOf(board), beforePromotion);
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestBoard)
#include "test_board.moc"
