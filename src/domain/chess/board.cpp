/**
 * @file
 * The chess board's moves, legal-move lookup and position loading.
 */

#include "board.h"

#include <algorithm>
#include <unordered_set>

namespace csrt::domain {
    bool Board::playMove(const chess::Move &move) {
        // The library plays whatever it is given, so check the move against the legal ones.
        if (std::ranges::find(m_legalMoveList, move) == m_legalMoveList.end()) {
            return false;
        }
        const auto prevState = m_board.getFen();
        m_board.makeMove(move);
        if (m_board.getFen() != prevState) {
            m_history.push_back({UCIMove(chess::uci::moveToUci(move)), move});
            updateLegalMoves();
            return true;
        }
        return false;
    }

    // [docs: load-fen]
    bool Board::setFen(const FEN &fen) {
        // The library may change the board part-way through a FEN it rejects, and it clears its
        // own undo history on every call, so keep a whole copy to restore on failure.
        const chess::Board saved = m_board;
        if (!m_board.setFen(fen.value())) {
            m_board = saved;
            return false;
        }
        m_history.clear();
        updateLegalMoves();
        return true;
    }
    // [/docs: load-fen]

    std::unordered_set<Square> Board::legalTargetsFrom(const Square &square) const {
        if (!isEnabledSquare(square))
            return {};
        return m_legalMoves.at(square);
    }

    std::vector<UCIMove> Board::legalMovesBetween(const Square &from, const Square &to) const {
        std::vector<UCIMove> moves;
        for (const auto &move : m_legalMoveList) {
            if (move.from() == from.toChessLib() && move.to() == to.toChessLib()) {
                moves.emplace_back(chess::uci::moveToUci(move));
            }
        }
        return moves;
    }

    std::vector<UCIMove> Board::history() const {
        std::vector<UCIMove> moves;
        moves.reserve(m_history.size());
        for (const auto &played : m_history) {
            moves.push_back(played.uci);
        }
        return moves;
    }

    bool Board::isEnabledSquare(const Square &square) const {
        return m_legalMoves.contains(square);
    }

    std::vector<PieceData> Board::allPieces() const {
        std::vector<PieceData> pieces = {};
        for (int i = 0; i < SQUARE_COUNT; i++) {
            const auto square = chess::Square(i);
            const auto piece = m_board.at(square);
            if (piece != chess::Piece::NONE) {
                pieces.push_back({pieceTypeFactory(std::string(piece)), {square}});
            }
        }
        return pieces;
    }

    bool Board::undoMove(const chess::Move &m) {
        const auto prevState = m_board.getFen();
        m_board.unmakeMove(m);
        if (m_board.getFen() != prevState) {
            updateLegalMoves();
            return true;
        }
        return false;
    }

    void Board::updateLegalMoves() {
        m_legalMoves.clear();
        m_legalMoveList.clear();
        chess::movegen::legalmoves<chess::movegen::MoveGenType::ALL>(m_legalMoveList, m_board);
        for (const auto &move : m_legalMoveList) {
            m_legalMoves[{move.from()}].insert({move.to()});
        }
    }
} // namespace csrt::domain
