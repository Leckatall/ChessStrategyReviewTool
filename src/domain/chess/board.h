//
// Created by Lecka on 19/09/2025.
//

#ifndef CHESSREPO_BOARD_H
#define CHESSREPO_BOARD_H
#include <stack>
#include <unordered_set>

#include "chess.hpp"
#include "piece.h"
#include "primitives.h"
#include "types/fen.h"
#include "types/uci_move.h"

namespace csrt::domain {
    class Board : chess::Board {
    public:
        Board() {
            m_legalMoves = {};
            updateLegalMoves();
        }

        // explicit Board(const chess::Board &new_board) : chess::Board(new_board) {
        // }

        bool playMove(const chess::Move &move);
        bool playMove(const UCIMove &move) { return playMove(chess::uci::uciToMove(*this, move)); }
        bool playMove(const Move &move) { return playMove(move.toChessLib()); }
        bool playMove(const Square &from, const Square &to) { return playMove({from, to}); }

        FEN fen() const { return getFen(); }
        void setFen(const FEN &fen) { setFen(fen); }

        [[nodiscard]] std::unordered_set<Square> legalTargetsFrom(const Square &square) const;
        PieceType pieceAt(const Square &square) const {
            return pieceTypeFactory(std::string(at(square.toChessLib())));
        }
        [[nodiscard]] bool isEnabledSquare(const Square &square) const;
        std::vector<PieceData> allPieces();

        // New Functionality
        std::stack<chess::Move> history() { return m_moveStack; }

        bool undoLastMove() {
            if (m_moveStack.empty()) {
                return false;
            }
            if (!undoMove(m_moveStack.top())) {
                return false;
            }
            m_moveStack.pop();
            return true;
        }

    private:
        // Move history must be stored in chess lib format,
        // as the same Move object can only undo itself
        bool undoMove(const chess::Move &m);
        void updateLegalMoves();

        std::stack<chess::Move> m_moveStack{};
        //std::unordered_map<FEN, std::vector<PieceData>> m_position_cache{};
        std::unordered_map<Square, std::unordered_set<Square>> m_legalMoves{};
    };
} // namespace csrt::domain

#endif //CHESSREPO_BOARD_H
