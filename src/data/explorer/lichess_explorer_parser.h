//
// Created by Lecka on 17/09/2025.
//

#ifndef CHESSREPO_LICHESS_EXPLORER_PARSER_H
#define CHESSREPO_LICHESS_EXPLORER_PARSER_H

#include <QJsonObject>

#include "types/collections.h"
#include "types/position/position_moves.h"
#include "types/position/position_stats.h"

namespace csrt::domain {
    class FEN;
}

namespace csrt::data {
    class LichessExplorerParser
    {
    public:
        static domain::PositionMoves parseResponse(
            const domain::FEN &fen,
            const QByteArray &response);

    private:
        static domain::PositionStats parseStats(const QJsonObject &pos);

        static domain::MoveData parseMove(const QJsonObject &moveInfo);
    };
} // namespace csrt::data

#endif //CHESSREPO_LICHESS_EXPLORER_PARSER_H
