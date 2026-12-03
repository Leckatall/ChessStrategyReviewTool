//
// Created by Lecka on 09/03/2025.
//

#ifndef LICHESSSERVICE_H
#define LICHESSSERVICE_H
#include <QObject>
#include <QNetworkAccessManager>
#include <utility>

#include "lichess_explorer_parser.h"
#include "lichess_request_builder.h"
#include "types/fen.h"
// DEPRECATED: includes the legacy csrt::models header, which sits outside the layers (ADR-0001 debt).
#include "models/datatypes.h"
#include "types/position/position_graph.h"

namespace csrt::data {
// DEPRECATED: implements no app-layer port, so presentation depends on this class (ADR-0001 debt).
class LichessExplorerService : public QObject {
    Q_OBJECT

public:
    // Setting up service
    explicit LichessExplorerService(QObject *parent = nullptr);

    explicit LichessExplorerService(const LichessRequestBuilder::Configs &config, QObject *parent = nullptr);

    void fetch_opening_data(const domain::FEN &fen);

signals:
    void gotOpeningGraph(const domain::PositionGraph &position_graph);

    void errorOccurred(QString errorMsg);

private slots:
    void handleOpeningReply(const domain::FEN &fen, QNetworkReply *reply);

    static void handleNetworkError(const QString &errorMessage);

private:

    void setAPIKey();
    QString m_lichess_token;

    void initConnections() const;

    QNetworkAccessManager m_net_client;
    LichessRequestBuilder m_request_builer;
    LichessExplorerParser m_parser;

    domain::PositionGraph m_cache{};

};
}



#endif //LICHESSSERVICE_H
