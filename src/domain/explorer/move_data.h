/**
 * @file
 * A move the opening explorer lists for a position, with the results of the games that played
 * it.
 */

#ifndef CHESSREPO_EXPLORER_MOVE_DATA_H
#define CHESSREPO_EXPLORER_MOVE_DATA_H
#include "position_stats.h"
#include "types/uci_move.h"

namespace csrt::domain {
    /** A move played from a position, and the results of the games in which it was played. */
    struct MoveData {
        UCIMove uci;         ///< The move, in UCI notation.
        PositionStats stats; ///< The results of the games in which the move was played.

        /** Creates an empty move with no games. */
        MoveData() = default;

        /** Creates the move @p uci with the results @p stats. */
        MoveData(const UCIMove &uci, const PositionStats &stats)
            : uci(uci),
              stats(stats) {}

        /** Moves are equal when the move and every count of its results are equal. */
        bool operator==(const MoveData &other) const {
            if (this->uci != other.uci)
                return false;
            if (this->stats != other.stats)
                return false;
            return true;
        }
    };
} // namespace csrt::domain

#endif //CHESSREPO_EXPLORER_MOVE_DATA_H
