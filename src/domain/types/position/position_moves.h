//
// Created by Lecka on 04/12/2026.
//

#ifndef CHESSREPO_POSITION_MOVES_H
#define CHESSREPO_POSITION_MOVES_H
#include <vector>

#include "types/collections.h"
#include "types/fen.h"
// After the headers above: position_stats.h uses Q_DECLARE_METATYPE without including <qmetatype.h>.
#include "position_stats.h"

namespace csrt::domain {
    // A position's statistics, and the moves played from it with the statistics of each.
    struct PositionMoves
    {
        FEN fen;
        PositionStats stats;
        std::vector<MoveData> moves;
    };
} // namespace csrt::domain

#endif //CHESSREPO_POSITION_MOVES_H
