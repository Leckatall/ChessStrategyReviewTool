//
// Created by Lecka on 09/03/2025.
//

#ifndef LICHESSSERVICE_H
#define LICHESSSERVICE_H
#include <unordered_map>
#include <utility>
#include <QNetworkAccessManager>
#include <QObject>

#include "lichess_explorer_parser.h"
#include "lichess_request_builder.h"
#include "ports/opening_explorer.h"
#include "types/fen.h"
#include "types/position/position_key.h"
#include "types/position/position_moves.h"

namespace csrt::data {
    // Implements the app layer's opening-explorer port with the Lichess opening explorer API.
    class LichessExplorerService : public application::OpeningExplorer {
        Q_OBJECT

    public:
        // Setting up service
        explicit LichessExplorerService(QObject *parent = nullptr);

        explicit LichessExplorerService(
            const LichessRequestBuilder::Configs &config,
            QObject *parent = nullptr);

        void explore(const domain::FEN &fen) override;

    private slots:
        void handleOpeningReply(const csrt::domain::FEN &fen, QNetworkReply *reply);

    private:
        void setAPIKey();
        QString m_lichessToken;

        QNetworkAccessManager m_netClient;
        LichessRequestBuilder m_requestBuiler;
        LichessExplorerParser m_parser;

        // Only positions that were fetched. The key ignores move counters, so transpositions share
        // an entry.
        std::unordered_map<domain::PositionKey, domain::PositionMoves> m_cache{};
    };
} // namespace csrt::data

#endif //LICHESSSERVICE_H
