#include "explore_position.h"

namespace csrt::application {
    ExplorePosition::ExplorePosition(Session &session, ExplorerSession &explorer, QObject *parent)
        : QObject(parent),
          m_session(session),
          m_explorer(explorer) {
        connect(&m_session, &Session::positionChanged, this, &ExplorePosition::onPositionChanged);
        connect(&m_explorer, &ExplorerSession::resultReady, this, &ExplorePosition::onResultReady);
        connect(&m_explorer, &ExplorerSession::failed, this, &ExplorePosition::onFailed);
        // No positionChanged() announces the position the session starts in, so follow it here.
        onPositionChanged();
    }

    // [docs: request-position-statistics]
    void ExplorePosition::onPositionChanged() {
        m_explorer.explore(currentPosition());
    }
    // [/docs: request-position-statistics]

    std::optional<domain::PositionMoves> ExplorePosition::currentResult() const {
        return m_explorer.result(currentPosition());
    }

    bool ExplorePosition::playMove(const domain::UCIMove &move) {
        return m_session.playMove(move);
    }

    domain::PositionKey ExplorePosition::currentPosition() const {
        return domain::PositionKey(m_session.board().fen());
    }

    // [docs: match-explorer-replies]
    void ExplorePosition::explore() {
        m_explorer.refresh(currentPosition());
    }

    void ExplorePosition::onResultReady(const domain::PositionMoves &position) {
        // Read now, not when the request was made: the session may have moved on since.
        if (position.key != currentPosition()) {
            return;
        }
        emit explored(position);
    }

    void ExplorePosition::onFailed(const domain::PositionKey &position, const QString &message) {
        if (position != currentPosition()) {
            return;
        }
        emit failed(message);
    }
    // [/docs: match-explorer-replies]
} // namespace csrt::application
