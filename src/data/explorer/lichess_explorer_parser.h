//
// Created by Lecka on 17/09/2025.
//

#ifndef CHESSREPO_LICHESS_EXPLORER_PARSER_H
#define CHESSREPO_LICHESS_EXPLORER_PARSER_H

#include <QJsonObject>

#include "domain/types/position/position_stats.h"

namespace csrt::domain {
    class FEN;
    class UCIMove;
    class PositionGraph;
}

namespace csrt::data {
    class LichessExplorerParser {
    public:
        static domain::PositionGraph handle_reponse(const domain::FEN &fen, const QByteArray &response);
    private:
        static domain::PositionStats parseStats(const QJsonObject &pos);

        static void addMoveEdge(domain::PositionGraph &graph, const domain::FEN &start_fen,
                                const QJsonObject &moveInfo);
    };
}

#endif //CHESSREPO_LICHESS_EXPLORER_PARSER_H