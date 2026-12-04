//
// Created by Lecka on 17/09/2025.
//

#ifndef CHESSREPO_POSITION_STATS_H
#define CHESSREPO_POSITION_STATS_H
#include <cstdint>

namespace csrt::domain {
    struct PositionStats
    {
        std::int64_t games = 0;
        std::int64_t whiteWins = 0;
        std::int64_t draws = 0;
        std::int64_t blackWins = 0;

        // helper methods
        [[nodiscard]] double whiteWr() const {
            return games > 0 ? static_cast<double>(whiteWins) / games : 0.0;
        }

        [[nodiscard]] double blackWr() const {
            return games > 0 ? static_cast<double>(blackWins) / games : 0.0;
        }

        [[nodiscard]] double drawRate() const {
            return games > 0 ? static_cast<double>(draws) / games : 0.0;
        }

        bool operator==(const PositionStats &other) const = default;
    };
} // namespace csrt::domain

Q_DECLARE_METATYPE(csrt::domain::PositionStats)

#endif //CHESSREPO_POSITION_STATS_H
