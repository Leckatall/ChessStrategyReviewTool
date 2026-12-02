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
#include "domain/types/fen.h"
#include "domain/types/uci_move.h"

namespace csrt::domain {
    class Board : chess::Board {

    public:
        Board() {m_legal_moves = {}; update_legal_moves();}

        // explicit Board(const chess::Board &new_board) : chess::Board(new_board) {
        // }

        bool playMove(const chess::Move &move);
        bool playMove(const UCIMove &move) { return playMove(chess::uci::uciToMove(*this, move));}
        bool playMove(const Move &move) {return playMove(move.toChessLib());}
        bool playMove(const Square &from, const Square &to) { return playMove({from, to});}

        FEN fen() const { return getFen(); }
        void set_fen(const FEN &fen) { setFen(fen);}

        [[nodiscard]] std::unordered_set<Square>
        get_legal_targets_from(const Square &square) const;
        PieceType piece_at(const Square &square) const {
            return PieceTypeFactory(std::string(at(square.toChessLib())));
        }
        [[nodiscard]] bool is_enabled_square(const Square &square) const;
        std::vector<PieceData> getAllPieces();

        // New Functionality
        std::stack<chess::Move> get_history() { return m_move_stack; }

        bool undo_last_move() {
            if (m_move_stack.empty()) { return false; }
            if (!undo_move(m_move_stack.top())) { return false; }
            m_move_stack.pop();
            return true;
        }

    private:
        // Move history must be stored in chess lib format as the same Move object can only undo itself
        bool undo_move(const chess::Move &m);
        void update_legal_moves();

        std::stack<chess::Move> m_move_stack{};
        //std::unordered_map<FEN, std::vector<PieceData>> m_position_cache{};
        std::unordered_map<Square, std::unordered_set<Square>> m_legal_moves{};
    };
}


#endif //CHESSREPO_BOARD_H
