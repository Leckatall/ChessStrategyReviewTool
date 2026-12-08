//
// Created by Lecka on 17/09/2025.
//

#ifndef CHESSREPO_LICHESS_EXPLORER_PARSER_H
#define CHESSREPO_LICHESS_EXPLORER_PARSER_H

#include <QJsonObject>

#include "explorer/move_data.h"
#include "explorer/position_moves.h"
#include "explorer/position_stats.h"

namespace csrt::domain {
    class PositionKey;
}

namespace csrt::data {
    class LichessExplorerParser {
    public:
        static domain::PositionMoves parseResponse(
            const domain::PositionKey &position,
            const QByteArray &response);

    private:
        static domain::PositionStats parseStats(const QJsonObject &pos);

        static domain::MoveData parseMove(const QJsonObject &moveInfo);
    };
} // namespace csrt::data

#endif //CHESSREPO_LICHESS_EXPLORER_PARSER_H
