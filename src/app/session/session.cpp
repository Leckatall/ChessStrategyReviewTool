#include "session.h"

#include <algorithm>

namespace csrt::application {
    Session::Session(QObject *parent)
        : QObject(parent) {}

    bool Session::playMove(const domain::UCIMove &move) {
        if (!m_board.playMove(move)) {
            return false;
        }
        announceNewPosition();
        return true;
    }

    bool Session::undoMove() {
        if (!m_board.undoLastMove()) {
            return false;
        }
        announceNewPosition();
        return true;
    }

    bool Session::addArrow(const domain::Arrow &arrow) {
        if (std::ranges::find(m_arrows, arrow) != m_arrows.end()) {
            return false;
        }
        m_arrows.push_back(arrow);
        emit arrowsChanged();
        return true;
    }

    // [docs: clear-arrows-on-new-position]
    void Session::announceNewPosition() {
        // Cleared before positionChanged(), so its listeners already see no arrows.
        const bool hadArrows = !m_arrows.empty();
        m_arrows.clear();
        emit positionChanged();
        if (hadArrows) {
            emit arrowsChanged();
        }
    }
    // [/docs: clear-arrows-on-new-position]
} // namespace csrt::application
