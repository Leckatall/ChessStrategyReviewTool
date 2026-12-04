//
// Created by Lecka on 04/12/2026.
//

#ifndef CHESSREPO_EXPLORE_POSITION_H
#define CHESSREPO_EXPLORE_POSITION_H
#include <optional>
#include <QObject>
#include <QString>

#include "ports/opening_explorer.h"
#include "types/fen.h"
#include "types/position/position_moves.h"

namespace csrt::application {
    // Explores positions through the opening-explorer port. Only the answer to the most recent request is published.
    class ExplorePosition : public QObject
    {
        Q_OBJECT

    public:
        explicit ExplorePosition(OpeningExplorer &explorer, QObject *parent = nullptr);

        void explore(const domain::FEN &fen);

    signals:
        void explored(const csrt::domain::PositionMoves &position);

        void failed(const QString &message);

    private:
        void onExplored(const domain::PositionMoves &position);

        void onFailed(const domain::FEN &fen, const QString &message);

        OpeningExplorer &m_explorer;
        std::optional<domain::FEN> m_latestRequest;
    };
} // namespace csrt::application

#endif //CHESSREPO_EXPLORE_POSITION_H
