#include "explorer_session.h"

namespace csrt::application {
    ExplorerSession::ExplorerSession(OpeningExplorer &explorer, QObject *parent)
        : QObject(parent),
          m_explorer(explorer) {
        connect(&m_explorer, &OpeningExplorer::explored, this, &ExplorerSession::onExplored);
        connect(&m_explorer, &OpeningExplorer::failed, this, &ExplorerSession::onFailed);
    }

    std::optional<domain::PositionMoves> ExplorerSession::result(
        const domain::PositionKey &position) const {
        if (const auto it = m_results.find(position); it != m_results.end()) {
            return it->second;
        }
        return std::nullopt;
    }

    bool ExplorerSession::isPending(const domain::PositionKey &position) const {
        return m_pending.contains(position);
    }

    // [docs: answer-or-ask]
    void ExplorerSession::explore(const domain::PositionKey &position) {
        // A copy, not a reference into m_results: a listener may store another result.
        if (const auto stored = result(position)) {
            emit resultReady(*stored);
            return;
        }
        if (m_pending.contains(position)) {
            return;
        }
        refresh(position);
    }

    void ExplorerSession::refresh(const domain::PositionKey &position) {
        // Marked before asking: the port may answer during the call.
        m_pending.insert(position);
        m_explorer.explore(position);
    }
    // [/docs: answer-or-ask]

    // [docs: store-explorer-replies]
    void ExplorerSession::onExplored(const domain::PositionMoves &position) {
        m_pending.erase(position.key);
        m_results.insert_or_assign(position.key, position);
        emit resultReady(position);
    }

    void ExplorerSession::onFailed(const domain::PositionKey &position, const QString &message) {
        m_pending.erase(position);
        emit failed(position, message);
    }
    // [/docs: store-explorer-replies]
} // namespace csrt::application
