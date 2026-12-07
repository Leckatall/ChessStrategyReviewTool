/**
 * @file
 * The results of the games that reached a position, as the opening explorer counts them.
 */

#ifndef CHESSREPO_EXPLORER_POSITION_STATS_H
#define CHESSREPO_EXPLORER_POSITION_STATS_H
#include <cstdint>

namespace csrt::domain {
    /**
     * How many games reached a position, and how they ended. For a move, the games are those in
     * which the move was played.
     */
    struct PositionStats {
        std::int64_t games = 0;     ///< The number of games.
        std::int64_t whiteWins = 0; ///< The games White won.
        std::int64_t draws = 0;     ///< The games drawn.
        std::int64_t blackWins = 0; ///< The games Black won.

        /** The fraction of the games White won, from 0 to 1; 0 when there are no games. */
        [[nodiscard]] double whiteWr() const {
            return games > 0 ? static_cast<double>(whiteWins) / games : 0.0;
        }

        /** The fraction of the games Black won, from 0 to 1; 0 when there are no games. */
        [[nodiscard]] double blackWr() const {
            return games > 0 ? static_cast<double>(blackWins) / games : 0.0;
        }

        /** The fraction of the games drawn, from 0 to 1; 0 when there are no games. */
        [[nodiscard]] double drawRate() const {
            return games > 0 ? static_cast<double>(draws) / games : 0.0;
        }

        /** Statistics are equal when every count is equal. */
        bool operator==(const PositionStats &other) const = default;
    };
} // namespace csrt::domain

#endif //CHESSREPO_EXPLORER_POSITION_STATS_H
