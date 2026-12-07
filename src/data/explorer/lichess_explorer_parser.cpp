//
// Created by Lecka on 17/09/2025.
//

#include "lichess_explorer_parser.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#include "types/fen.h"
#include "types/position/position_stats.h"

using namespace csrt::data;
using namespace csrt::domain;

PositionStats LichessExplorerParser::parseStats(const QJsonObject &pos) {
    // toInteger, not toInt: popular positions have more wins than an int holds, and toInt
    // returns 0 for those.
    const std::int64_t whiteWins = pos.value("white").toInteger();
    const std::int64_t draws = pos.value("draws").toInteger();
    const std::int64_t blackWins = pos.value("black").toInteger();
    const std::int64_t games = whiteWins + draws + blackWins;

    // TODO: Re-implement opening names and eco codes
    // csrt::models::Opening opener;
    // if (auto openingVal = json.value("opening"); !openingVal.isNull()) {
    //     auto opening = openingVal.toObject();
    //     opener.name = opening.value("name").toString();
    //     opener.eco = opening.value("eco").toString();
    // }

    return PositionStats{games, whiteWins, draws, blackWins};
}

MoveData LichessExplorerParser::parseMove(const QJsonObject &moveInfo) {
    return MoveData{UCIMove(moveInfo.value("uci").toString().toStdString()), parseStats(moveInfo)};
}

PositionMoves LichessExplorerParser::parseResponse(const FEN &fen, const QByteArray &response) {
    const auto root = QJsonDocument::fromJson(response).object();

    PositionMoves position{fen, parseStats(root), {}};
    const auto moves = root.value("moves").toArray();
    position.moves.reserve(moves.size());
    for (const auto &move : moves) {
        position.moves.push_back(parseMove(move.toObject()));
    }

    return position;
}
