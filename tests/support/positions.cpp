/**
 * @file
 * Positions and opening explorer replies that several tests share.
 */

#include "positions.h"

#include "chess/board.h"
#include "notation/position_key.h"

namespace csrt::test {
    domain::FEN afterE4() {
        return domain::FEN("rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq - 0 1");
    }

    QString fenAfter(const domain::UCIMove &move) {
        domain::Board board;
        board.playMove(move);
        return QString::fromStdString(board.fen().value());
    }

    domain::PositionMoves startPosition() {
        return {
            domain::PositionKey(domain::FEN::startingPosition()),
            domain::PositionStats{100, 40, 30, 30},
            {domain::MoveData{domain::UCIMove("e2e4"), E4_STATS},
             domain::MoveData{domain::UCIMove("d2d4"), D4_STATS}}};
    }

    QString startSummary() {
        return QStringLiteral("Games: 100\nWhite Wins: 40\nDraws: 30\nBlack Wins: 30");
    }
} // namespace csrt::test
