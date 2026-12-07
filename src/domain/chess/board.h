/**
 * @file
 * The chess board: a position, the moves played to reach it and its legal moves.
 */

#ifndef CHESSREPO_BOARD_H
#define CHESSREPO_BOARD_H
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "chess.hpp"
#include "piece.h"
#include "primitives.h"
#include "types/fen.h"
#include "types/uci_move.h"

namespace csrt::domain {
    /**
     * A chess position that moves can be played on and taken back.
     *
     * It starts at the standard starting position and keeps the moves played since then (or since
     * the last setFen()), so that undoLastMove() can take them back one at a time.
     */
    class Board {
    public:
        /** Creates a board at the starting position. */
        Board() { updateLegalMoves(); }

        /**
         * Plays @p move, given in UCI notation, if it is legal in the current position.
         *
         * Castling is the king's two-square move (`e1g1`), and a promotion names its piece
         * (`e7e8q`).
         *
         * @returns false, leaving the position and its history unchanged, if the move is not
         *          legal.
         */
        bool playMove(const UCIMove &move) {
            return playMove(chess::uci::uciToMove(m_board, move.value()));
        }

        /**
         * Plays the plain move @p move if it is legal. A plain move can't castle, capture en
         * passant or promote, so those are refused; use playMove(const UCIMove &) for them.
         *
         * @returns false, leaving the position and its history unchanged, if the move is not
         *          legal.
         */
        bool playMove(const Move &move) { return playMove(move.toChessLib()); }

        /** Plays the plain move from @p from to @p to. The same as playMove(const Move &). */
        bool playMove(const Square &from, const Square &to) { return playMove({from, to}); }

        /** The current position. */
        [[nodiscard]] FEN fen() const { return FEN(m_board.getFen()); }

        /**
         * Replaces the position with @p fen and forgets the moves played so far.
         *
         * @returns false, leaving the position, its history and its legal moves unchanged, if the
         *          chess library rejects @p fen.
         */
        bool setFen(const FEN &fen);

        /**
         * The squares the piece on @p square can move to; none if it can't move.
         *
         * A king that can castle has its own rook's square as a target, because the chess library
         * describes castling as the king moving onto that rook.
         */
        [[nodiscard]] std::unordered_set<Square> legalTargetsFrom(const Square &square) const;

        /**
         * The legal moves from @p from to @p to, in UCI notation; none if there are none.
         *
         * The squares are those of legalTargetsFrom(), so castling is found by the king's own
         * rook's square and comes back as the king's two-square move (`e1g1`). A pawn reaching
         * the last rank gives one move for each promotion piece.
         */
        [[nodiscard]] std::vector<UCIMove> legalMovesBetween(const Square &from, const Square &to)
            const;

        /** The piece on @p square, or PieceType::None if it is empty. */
        [[nodiscard]] PieceType pieceAt(const Square &square) const {
            return pieceTypeFactory(std::string(m_board.at(square.toChessLib())));
        }

        /** Whether the piece on @p square has a legal move. */
        [[nodiscard]] bool isEnabledSquare(const Square &square) const;

        /** Every piece on the board, with the square it stands on. */
        [[nodiscard]] std::vector<PieceData> allPieces() const;

        /**
         * The moves played since the starting position or the last setFen(), oldest first, in UCI
         * notation as legalMovesBetween() gives them.
         */
        [[nodiscard]] std::vector<UCIMove> history() const;

        /**
         * Takes back the last move played.
         *
         * @returns false if no move has been played or the position doesn't change.
         */
        bool undoLastMove() {
            if (m_history.empty()) {
                return false;
            }
            if (!undoMove(m_history.back().libraryMove)) {
                return false;
            }
            m_history.pop_back();
            return true;
        }

    private:
        /**
         * A move played on the board, kept both ways it is needed.
         *
         * The library's unmakeMove() needs the move as the library encoded it in the position
         * before the move: castling as the king moving onto its own rook, the promotion piece and
         * the en passant flag. That encoding can't be rebuilt from UCI once the move is played,
         * and the library keeps its own record private, so the board keeps the library's move.
         */
        struct PlayedMove {
            UCIMove uci;             ///< The move in UCI notation, as history() gives it.
            chess::Move libraryMove; ///< The move as the library played it, to undo it with.
        };

        /**
         * Plays @p move and records it; false, changing nothing, if it isn't legal or the
         * position doesn't change.
         */
        bool playMove(const chess::Move &move);

        /**
         * Undoes @p m, which must be the last move played; false if the position doesn't change.
         */
        bool undoMove(const chess::Move &m);
        void updateLegalMoves();

        chess::Board m_board;
        /// The moves played since the starting position or the last setFen(), oldest first.
        std::vector<PlayedMove> m_history{};
        std::unordered_map<Square, std::unordered_set<Square>> m_legalMoves{};
        /// Every legal move in the current position, as the chess library generates them.
        chess::Movelist m_legalMoveList{};
    };
} // namespace csrt::domain

#endif //CHESSREPO_BOARD_H
