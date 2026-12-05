//
// Created by Lecka on 04/12/2026.
//

#include "explore_position.h"

namespace csrt::application {
    ExplorePosition::ExplorePosition(OpeningExplorer &explorer, QObject *parent)
        : QObject(parent),
          m_explorer(explorer) {
        connect(&m_explorer, &OpeningExplorer::explored, this, &ExplorePosition::onExplored);
        connect(&m_explorer, &OpeningExplorer::failed, this, &ExplorePosition::onFailed);
    }

    // [docs: match-explorer-replies]
    void ExplorePosition::explore(const domain::FEN &fen) {
        // Set before asking: the explorer may answer during the call.
        m_latestRequest = fen;
        m_explorer.explore(fen);
    }

    void ExplorePosition::onExplored(const domain::PositionMoves &position) {
        if (m_latestRequest != position.fen) {
            return;
        }
        emit explored(position);
    }

    void ExplorePosition::onFailed(const domain::FEN &fen, const QString &message) {
        if (m_latestRequest != fen) {
            return;
        }
        emit failed(message);
    }
    // [/docs: match-explorer-replies]
} // namespace csrt::application
