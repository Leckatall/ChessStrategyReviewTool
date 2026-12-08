//
// Created by Lecka on 17/09/2025.
//

#include "lichess_request_builder.h"

#include <QUrlQuery>

using namespace csrt::data;
QUrl LichessRequestBuilder::buildApiUrl(const csrt::domain::PositionKey &position) const {
    QUrl url(QString::fromStdString(lichessUrl));
    QUrlQuery query;
    query.addQueryItem("fen", QString::fromStdString(position.value()));

    // Add configuration parameters
    for (auto [key, value] : config.toMap()) {
        if (!value.empty()) {
            query.addQueryItem(QString::fromStdString(key), QString::fromStdString(value));
        }
    }

    url.setQuery(query);
    return url;
}
