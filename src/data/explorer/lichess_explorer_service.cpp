//
// Created by Lecka on 09/03/2025.
//

#include "lichess_explorer_service.h"

#include <utility>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QUrlQuery>

namespace csrt::data {
    LichessExplorerService::LichessExplorerService(QObject *parent)
        : OpeningExplorer(parent),
          m_netClient(this) {
        setAPIKey();
    }

    LichessExplorerService::LichessExplorerService(
        const LichessRequestBuilder::Configs &config,
        QObject *parent)
        : OpeningExplorer(parent),
          m_netClient(this),
          m_requestBuiler(config) {}

    void LichessExplorerService::explore(const domain::FEN &fen) {
        // [docs: reply-from-cache]
        if (const auto it = m_cache.find(domain::PositionKey(fen)); it != m_cache.end()) {
            // The key ignores move counters, so answer with the exact FEN that was asked for.
            auto position = it->second;
            position.fen = fen;
            emit explored(position);
            return;
        }
        // [/docs: reply-from-cache]
        QNetworkRequest request(m_requestBuiler.buildApiUrl(fen));
        request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
        request.setRawHeader("Authorization", ("Bearer " + m_lichessToken).toUtf8());
        QNetworkReply *reply = m_netClient.get(request);

        connect(reply, &QNetworkReply::finished, this, [this, reply, fen] {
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
        m_lichessToken = loadEnv(envPath).value("lichessToken");
        if (m_lichessToken.isEmpty())
            qFatal("API_KEY not set in .env");
    }
} // namespace csrt::data
