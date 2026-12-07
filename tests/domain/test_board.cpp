/**
 * @file
 * Tests for domain::Board.
 */

#include <unordered_set>
#include <QtTest/QtTest>

#include "chess/board.h"

using csrt::domain::Board;
using csrt::domain::FEN;
using csrt::domain::Square;
using csrt::domain::UCIMove;

namespace {
    /// The e2 square.
    const Square E2(5, 2);
    /// The e3 square.
    const Square E3(5, 3);
    /// The e4 square.
    const Square E4(5, 4);
    /// The e5 square.
    const Square E5(5, 5);
    /// The e6 square.
    const Square E6(5, 6);
    /// The e7 square.
    const Square E7(5, 7);

    /** Returns the FEN of @p board's position, as a QString for QCOMPARE. */
    QString fenOf(const Board &board) {
        return QString::fromStdString(board.fen());
    }

    /**
     * Returns the FEN after 1. e4, as the library writes it: with no en passant square, because
     * no capture is possible.
     */
    FEN afterE4() {
        return FEN("rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq - 0 1");
    }
} // namespace

namespace csrt::test {
    /** Tests of domain::Board: legal targets, playing and undoing moves, and loading a FEN. */
    class TestBoard : public QObject {
        Q_OBJECT
    private slots:
        void startingPositionHas32Pieces();
        void legalTargetsFromE2();
        void noTargetsForOpponentPiece();
        void playAndUndoRestoresPosition();
        void setFenLoadsPosition();
        void setFenFailureKeepsPosition();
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

    /** Loading a FEN sets the position and its legal moves, and empties the move stack. */
    void TestBoard::setFenLoadsPosition() {
        Board board;

        QVERIFY(board.setFen(afterE4()));

        QCOMPARE(fenOf(board), QString::fromStdString(afterE4()));
        QVERIFY(board.legalTargetsFrom(E7) == (std::unordered_set<Square>{E6, E5}));
        QVERIFY(board.history().empty());
    }

    /**
     * A FEN that the library rejects leaves the position, move stack and legal moves unchanged,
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
        QCOMPARE(fenOf(board), QString::fromStdString(FEN::startingPosition()));
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestBoard)
#include "test_board.moc"
