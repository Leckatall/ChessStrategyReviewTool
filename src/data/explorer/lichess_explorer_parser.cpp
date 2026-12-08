//
// Created by Lecka on 17/09/2025.
//

#include "lichess_explorer_parser.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#include "explorer/position_stats.h"
#include "notation/position_key.h"

using namespace csrt::data;
using namespace csrt::domain;

PositionStats LichessExplorerParser::parseStats(const QJsonObject &pos) {
    // toInteger, not toInt: popular positions have more wins than an int holds, and toInt
    // returns 0 for those.
    const std::int64_t whiteWins = pos.value("white").toInteger();
    const std::int64_t draws = pos.value("draws").toInteger();
    const std::int64_t blackWins = pos.value("black").toInteger();
    const std::int64_t games = whiteWins + draws + blackWins;

    // TODO: Re-implement opening names and ECO codes: the response's "opening" object, when not
    // null, holds them as "name" and "eco".

    return PositionStats{games, whiteWins, draws, blackWins};
}

MoveData LichessExplorerParser::parseMove(const QJsonObject &moveInfo) {
    return MoveData{UCIMove(moveInfo.value("uci").toString().toStdString()), parseStats(moveInfo)};
}

PositionMoves LichessExplorerParser::parseResponse(
    const PositionKey &position,
    const QByteArray &response) {
    const auto root = QJsonDocument::fromJson(response).object();

    PositionMoves result{position, parseStats(root), {}};
    const auto moves = root.value("moves").toArray();
    result.moves.reserve(moves.size());
    for (const auto &move : moves) {
        result.moves.push_back(parseMove(move.toObject()));
    }

    return result;
}
