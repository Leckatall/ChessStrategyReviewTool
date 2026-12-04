//
// Created by Lecka on 20/09/2025.
//

#ifndef CHESSREPO_QJSON_PARSER_H
#define CHESSREPO_QJSON_PARSER_H
#include <QJsonObject>

namespace csrt::domain {
    class PositionGraph;
    struct PositionNode;
    struct PositionStats;
    struct MoveEdge;
    struct Header;
    struct RepertoireData;
} // namespace csrt::domain

namespace csrt::data {
    struct QJsonParser
    {
        static QJsonObject toJson(const domain::Header &header);

        static QJsonObject toJson(const domain::MoveEdge &edge);

        static QJsonObject toJson(const domain::PositionStats &stats);

        static QJsonObject toJson(const domain::PositionNode &node);

        static QJsonObject toJson(const domain::PositionGraph &graph);

        static QJsonObject toJson(const domain::RepertoireData &repertoire);
    };
} // namespace csrt::data

#endif //CHESSREPO_QJSON_PARSER_H