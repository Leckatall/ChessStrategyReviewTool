/**
 * @file
 * Positions and opening explorer replies that several tests share. A test that uses them lists
 * positions.cpp in its sources.
 */

#ifndef CHESSREPO_POSITIONS_H
#define CHESSREPO_POSITIONS_H
#include <QString>

#include "explorer/position_moves.h"
#include "notation/fen.h"
#include "notation/uci_move.h"

/** The tests, one Qt Test class per file, and the support code they share. */
namespace csrt::test {
    /// The statistics of 1. e4 in startPosition(): 60 of its 100 games.
    inline const domain::PositionStats E4_STATS{60, 25, 20, 15};
    /// The statistics of 1. d4 in startPosition(): 40 of its 100 games.
    inline const domain::PositionStats D4_STATS{40, 15, 10, 15};

    /**
     * Returns the FEN after 1. e4, written out as the library writes it: with no en passant
     * square, because no capture is possible.
     */
    domain::FEN afterE4();

    /** Returns the FEN after @p move is played from the starting position, as a QString. */
    QString fenAfter(const domain::UCIMove &move);

    /**
     * Returns the starting position as the explorer reports it: 100 games and two moves, e2e4
     * with E4_STATS then d2d4 with D4_STATS.
     */
    domain::PositionMoves startPosition();

    /** Returns the summary text the explorer view model shows for startPosition(). */
    QString startSummary();
} // namespace csrt::test

#endif //CHESSREPO_POSITIONS_H
