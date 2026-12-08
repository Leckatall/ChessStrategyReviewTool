/**
 * @file
 * What the opening explorer reports for one position.
 */

#ifndef CHESSREPO_EXPLORER_POSITION_MOVES_H
#define CHESSREPO_EXPLORER_POSITION_MOVES_H
#include <vector>

#include "move_data.h"
#include "notation/position_key.h"
#include "position_stats.h"

namespace csrt::domain {
    /** A position's statistics, and the moves played from it with the statistics of each. */
    struct PositionMoves {
        PositionKey key;             ///< The position.
        PositionStats stats;         ///< The results of every game that reached the position.
        std::vector<MoveData> moves; ///< The moves played from it, in the explorer's order.

        /** Results are equal when the position, its statistics and every move are equal. */
        bool operator==(const PositionMoves &other) const = default;
    };
} // namespace csrt::domain

#endif //CHESSREPO_EXPLORER_POSITION_MOVES_H
