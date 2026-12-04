//
// Created by Lecka on 19/09/2025.
//

#include "board.h"

#include <unordered_set>

namespace csrt::domain {
    bool Board::playMove(const chess::Move &move) {
        const auto prevState = getFen();
        makeMove(move);
        if (getFen() != prevState) {
            m_moveStack.push(move);
            updateLegalMoves();
            return true;
        }
        return false;
    }

    std::unordered_set<Square> Board::legalTargetsFrom(const Square &square) const {
        if (!isEnabledSquare(square))
            return {};
        return m_legalMoves.at(square);
    }

    bool Board::isEnabledSquare(const Square &square) const {
        return m_legalMoves.contains(square);
    }

    std::vector<PieceData> Board::allPieces() {
        std::vector<PieceData> pieces = {};
        for (int i = 0; i < 64; i++) {
            const auto square = chess::Square(i);
            const auto piece = at(square);
            if (piece != chess::Piece::NONE) {
                pieces.push_back({pieceTypeFactory(std::string(piece)), {square}});
            }
        }
        return pieces;
    }

    bool Board::undoMove(const chess::Move &m) {
        const auto prevState = getFen();
        unmakeMove(m);
        if (getFen() != prevState) {
            updateLegalMoves();
            return true;
        }
        return false;
    }

    void Board::updateLegalMoves() {
        m_legalMoves.clear();
        chess::Movelist moves;
        chess::movegen::legalmoves<chess::movegen::MoveGenType::ALL>(moves, *this);
        for (auto move : moves) {
            m_legalMoves[{move.from()}].insert({move.to()});
        }
    }
} // namespace csrt::domain
