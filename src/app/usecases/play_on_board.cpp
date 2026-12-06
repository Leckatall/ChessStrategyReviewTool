#include "play_on_board.h"

#include "chess.hpp"
#include "types/uci_move.h"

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
        if (!legalTargetsFrom(from).contains(to)) {
            return false;
        }
        const domain::UCIMove move(chess::uci::moveToUci(domain::Move(from, to).toChessLib()));
        return m_session.playMove(move);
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
