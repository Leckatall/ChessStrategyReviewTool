/**
 * @file
 * Tests for domain::Board.
 */

#include "test_board.h"

#include <unordered_set>

#include "chess/board.h"

using csrt::domain::Board;
using csrt::domain::FEN;
using csrt::domain::Square;
using csrt::domain::UCIMove;

namespace {
    const Square E2(5, 2);
    const Square E3(5, 3);
    const Square E4(5, 4);
    const Square E5(5, 5);
    const Square E6(5, 6);
    const Square E7(5, 7);

    QString fenOf(const Board &board) {
        return QString::fromStdString(board.fen());
    }

    // The library writes no en passant square when no capture is possible.
    FEN afterE4() {
        return FEN("rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq - 0 1");
    }
} // namespace

namespace csrt::test {
    void TestBoard::startingPositionHas32Pieces() {
        const Board board;

        QCOMPARE(board.allPieces().size(), 32u);
    }

    void TestBoard::legalTargetsFromE2() {
        const Board board;

        QVERIFY(board.legalTargetsFrom(E2) == (std::unordered_set<Square>{E3, E4}));
    }

    void TestBoard::noTargetsForOpponentPiece() {
        const Board board;

        QVERIFY(board.legalTargetsFrom(E7).empty());
    }

    void TestBoard::playAndUndoRestoresPosition() {
        Board board;
        const QString start = fenOf(board);

        QVERIFY(board.playMove(UCIMove("e2e4")));
        QVERIFY(fenOf(board) != start);

        QVERIFY(board.undoLastMove());
        QCOMPARE(fenOf(board), start);
    }

    void TestBoard::setFenLoadsPosition() {
        Board board;

        QVERIFY(board.setFen(afterE4()));

        QCOMPARE(fenOf(board), QString::fromStdString(afterE4()));
        QVERIFY(board.legalTargetsFrom(E7) == (std::unordered_set<Square>{E6, E5}));
        QVERIFY(board.history().empty());
    }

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
