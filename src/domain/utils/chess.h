//
// Created by Lecka on 18/09/2025.
//

#ifndef CHESSREPO_CHESS_H
#define CHESSREPO_CHESS_H
#include "chess.hpp"
#include "types/fen.h"
#include "types/uci_move.h"

// DEPRECATED: declared outside namespace csrt::domain.
namespace csrt::utils {
    inline domain::FEN resultOfMove(const domain::FEN &fen, const domain::UCIMove &move) {
        chess::Board board(fen);
        board.makeMove(chess::uci::uciToMove(board, move));
        return domain::FEN(board.getFen());
    }
    inline std::vector<domain::UCIMove> legalMovesFromFen(const domain::FEN &fen) {
        const chess::Board board(fen);
        chess::Movelist moveList;
        chess::movegen::legalmoves<chess::movegen::MoveGenType::ALL>(moveList, board);
        std::vector<domain::UCIMove> moves;
        moves.reserve(moveList.size());
        for (const auto &move : moveList) {
            moves.push_back(chess::uci::moveToUci(move));
        }
        return moves;
    }
} // namespace csrt::utils
#endif //CHESSREPO_CHESS_H
