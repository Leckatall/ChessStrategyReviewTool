#include "moves.h"

#include "chess.hpp"
#include "notation/fen.h"

namespace csrt::domain {
    namespace {
        /** Loads @p position into @p board and finds its legal move with the given UCI text. */
        std::optional<chess::Move> loadLegalMove(
            chess::Board &board,
            const PositionKey &position,
            const UCIMove &move) {
            if (!board.setFen(position.value())) {
                return std::nullopt;
            }
            // The parser accepts incomplete diagrams, but move validation requires both kings.
            if (board.pieces(chess::PieceType::KING, chess::Color::WHITE).count() != 1 ||
                board.pieces(chess::PieceType::KING, chess::Color::BLACK).count() != 1) {
                return std::nullopt;
            }
            const auto candidate = chess::uci::uciToMove(board, move.value());
            // The parser can normalise other UCI text to a castling or en passant move.
            if (candidate == chess::Move::NO_MOVE ||
                chess::uci::moveToUci(candidate) != move.value()) {
                return std::nullopt;
            }
            // A pawn on its promotion rank has no forward square for isLegal() to check.
            if (chess::Square::back_rank(candidate.from(), ~board.sideToMove()) &&
                board.at(candidate.from()).type() == chess::PieceType::PAWN) {
                return std::nullopt;
            }
            if (board.isLegal(candidate)) {
                return candidate;
            }
            return std::nullopt;
        }
    } // namespace

    std::optional<std::string> san(const PositionKey &position, const UCIMove &move) {
        chess::Board board;
        if (const auto legal = loadLegalMove(board, position, move)) {
            return chess::uci::moveToSan(board, *legal);
        }
        return std::nullopt;
    }

    std::optional<PositionKey> positionAfter(const PositionKey &position, const UCIMove &move) {
        chess::Board board;
        if (const auto legal = loadLegalMove(board, position, move)) {
            board.makeMove<true>(*legal);
            return PositionKey(FEN(board.getFen()));
        }
        return std::nullopt;
    }
} // namespace csrt::domain
