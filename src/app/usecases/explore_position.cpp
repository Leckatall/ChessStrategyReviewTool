#include "explore_position.h"

namespace csrt::application {
    ExplorePosition::ExplorePosition(Session &session, OpeningExplorer &explorer, QObject *parent)
        : QObject(parent),
          m_session(session),
          m_explorer(explorer) {
        connect(&m_explorer, &OpeningExplorer::explored, this, &ExplorePosition::onExplored);
        connect(&m_explorer, &OpeningExplorer::failed, this, &ExplorePosition::onFailed);
        connect(&m_session, &Session::positionChanged, this, &ExplorePosition::onPositionChanged);
        // No positionChanged() announces the position the session starts in, so ask for it here.
        explore();
    }

    // [docs: request-position-statistics]
    void ExplorePosition::onPositionChanged() {
        if (m_latestRequest == domain::PositionKey(m_session.board().fen())) {
            return;
        }
        explore();
    }
    // [/docs: request-position-statistics]

    bool ExplorePosition::playMove(const domain::UCIMove &move) {
        return m_session.playMove(move);
    }

    // [docs: match-explorer-replies]
    void ExplorePosition::explore() {
        const domain::PositionKey position(m_session.board().fen());
        // Set before asking: the explorer may answer during the call.
        m_latestRequest = position;
        m_explorer.explore(position);
    }

    void ExplorePosition::onExplored(const domain::PositionMoves &position) {
        if (m_latestRequest != position.key) {
            return;
        }
        m_latestResult = position;
        emit explored(position);
    }

    void ExplorePosition::onFailed(const domain::PositionKey &position, const QString &message) {
        if (m_latestRequest != position) {
            return;
        }
        emit failed(message);
    }
    // [/docs: match-explorer-replies]
} // namespace csrt::application
