/**
 * @file
 * Standard algebraic notation, from the chess library.
 */

#include "notation.h"

#include "chess.hpp"

namespace csrt::domain {
    std::optional<std::string> san(const FEN &position, const UCIMove &move) {
        chess::Board board;
        if (!board.setFen(position.value())) {
            return std::nullopt;
        }
        chess::Movelist legalMoves;
        chess::movegen::legalmoves<chess::movegen::MoveGenType::ALL>(legalMoves, board);
        // Match on the legal moves' own UCI text, so the library is never asked to read a move
        // that isn't legal here.
        for (const auto &legal : legalMoves) {
            if (chess::uci::moveToUci(legal) == move.value()) {
                return chess::uci::moveToSan(board, legal);
            }
        }
        return std::nullopt;
    }
} // namespace csrt::domain
