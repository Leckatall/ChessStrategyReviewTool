//
// Created by Lecka on 19/09/2025.
//

#include "board.h"

#include <unordered_set>

namespace csrt::domain {
    bool Board::playMove(const chess::Move &move) {
        const auto prev_state = getFen();
        makeMove(move);
        if (getFen() != prev_state) {
            m_move_stack.push(move);
            update_legal_moves();
            return true;
        }
        return false;
    }

    std::unordered_set<Square> Board::get_legal_targets_from(const Square &square) const {
        if (!is_enabled_square(square)) return {};
        return m_legal_moves.at(square);
    }

    bool Board::is_enabled_square(const Square &square) const {
        return m_legal_moves.contains(square);
    }

    std::vector<PieceData> Board::getAllPieces() {
        std::vector<PieceData> pieces = {};
        for (int i = 0; i < 64; i++) {
            const auto square = chess::Square(i);
            const auto piece = at(square);
            if (piece != chess::Piece::NONE) {
                pieces.push_back({PieceTypeFactory(std::string(piece)), {square}});
            }
        }
        return pieces;
    }

    bool Board::undo_move(const chess::Move &m) {
        const auto prev_state = getFen();
        unmakeMove(m);
        if (getFen() != prev_state) {
            update_legal_moves();
            return true;
        }
        return false;
    }

    void Board::update_legal_moves() {
        m_legal_moves.clear();
        chess::Movelist moves;
        chess::movegen::legalmoves<chess::movegen::MoveGenType::ALL>(moves, *this);
        for (auto move: moves) {
            m_legal_moves[{move.from()}].insert({move.to()});
        }
    }
}
