//
// Created by Lecka on 09/03/2025.
//

#include "lichess_explorer_service.h"

#include <QNetworkRequest>
#include <QNetworkReply>
#include <QUrlQuery>
#include <utility>

namespace csrt::data {
    LichessExplorerService::LichessExplorerService(QObject *parent)
        : OpeningExplorer(parent),
          m_net_client(this) {
        setAPIKey();
    }

    LichessExplorerService::LichessExplorerService(const LichessRequestBuilder::Configs &config, QObject *parent)
        : OpeningExplorer(parent),
          m_net_client(this),
          m_request_builer(config) {
    }

    void LichessExplorerService::explore(const domain::FEN &fen) {
        if (const auto it = m_cache.find(domain::PositionKey(fen)); it != m_cache.end()) {
            // The key ignores move counters, so answer with the exact FEN that was asked for.
            auto position = it->second;
            position.fen = fen;
            emit explored(position);
            return;
        }
        QNetworkRequest request(m_request_builer.buildApiUrl(fen));
        request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
        request.setRawHeader("Authorization", ("Bearer " + m_lichess_token).toUtf8());
        QNetworkReply *reply = m_net_client.get(request);

        connect(reply, &QNetworkReply::finished, this,
                [this, reply, fen] {
                    handleOpeningReply(fen, reply);
                    reply->deleteLater();
                });
    }

    void LichessExplorerService::handleOpeningReply(const domain::FEN &fen, QNetworkReply *reply) {
        if (reply->error() == QNetworkReply::NoError) {
            const auto position = LichessExplorerParser::parseResponse(fen, reply->readAll());
            m_cache.insert_or_assign(domain::PositionKey(fen), position);
            emit explored(position);
        } else {
            qWarning() << "Lichess explorer request failed:" << reply->errorString();
            emit failed(fen, reply->errorString());
        }
    }

    void LichessExplorerService::setAPIKey() {
        const QString envPath = QCoreApplication::applicationDirPath() + "/.env";
        m_lichess_token = loadEnv(envPath).value("lichessToken");
        if (m_lichess_token.isEmpty())
            qFatal("API_KEY not set in .env");
    }
}
