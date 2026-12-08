#include "play_on_board.h"

#include <algorithm>

#include "notation/uci_move.h"

namespace csrt::application {
    PlayOnBoard::PlayOnBoard(Session &session, QObject *parent)
        : QObject(parent),
          m_session(session) {
        connect(&m_session, &Session::positionChanged, this, &PlayOnBoard::positionChanged);
        connect(&m_session, &Session::arrowsChanged, this, &PlayOnBoard::arrowsChanged);
    }

    std::vector<domain::PieceData> PlayOnBoard::pieces() const {
        return m_session.board().allPieces();
    }

    std::unordered_set<domain::Square> PlayOnBoard::legalTargetsFrom(
        const domain::Square &square) const {
        return m_session.board().legalTargetsFrom(square);
    }

    // [docs: play-checked-move]
    bool PlayOnBoard::playMove(const domain::Square &from, const domain::Square &to) {
        const std::vector<domain::UCIMove> moves = m_session.board().legalMovesBetween(from, to);
        if (moves.empty()) {
            return false;
        }
        // Several moves join the same squares only when a pawn promotes: choose the queen.
        const auto queen = std::ranges::find_if(moves, [](const domain::UCIMove &move) {
            return move.promotion() == 'q';
        });
        return m_session.playMove(queen != moves.end() ? *queen : moves.front());
    }
    // [/docs: play-checked-move]

    bool PlayOnBoard::undoMove() {
        return m_session.undoMove();
    }

    const std::vector<domain::Arrow> &PlayOnBoard::arrows() const {
        return m_session.arrows();
    }

    bool PlayOnBoard::drawArrow(const domain::Arrow &arrow) {
        if (arrow.from == arrow.to) {
            return false;
        }
        return m_session.addArrow(arrow);
    }
} // namespace csrt::application
