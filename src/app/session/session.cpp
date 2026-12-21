#include "session.h"

#include <algorithm>

#include "notation/fen.h"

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

    void Session::startFreshNavigation() {
        // The chess library always accepts the starting position, and setFen() forgets history.
        m_board.setFen(domain::FEN::startingPosition());
        announceNewPosition();
    }

    bool Session::addArrow(const domain::Arrow &arrow) {
        if (std::ranges::contains(m_arrows, arrow)) {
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
