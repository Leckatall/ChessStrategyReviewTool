/**
 * @file
 * The chess board: a position, the moves played to reach it and its legal moves.
 */

#ifndef CHESSREPO_BOARD_H
#define CHESSREPO_BOARD_H
#include <stack>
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
            return playMove(chess::uci::uciToMove(m_board, move));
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
        [[nodiscard]] FEN fen() const { return {m_board.getFen()}; }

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

        /** The moves played since the starting position or the last setFen(), latest on top. */
        [[nodiscard]] const std::stack<chess::Move> &history() const { return m_moveStack; }

        /**
         * Takes back the last move played.
         *
         * @returns false if no move has been played or the position doesn't change.
         */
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
        /**
         * Plays @p move and records it; false, changing nothing, if it isn't legal or the
         * position doesn't change.
         */
        bool playMove(const chess::Move &move);

        // Move history must be stored in chess lib format,
        // as the same Move object can only undo itself
        bool undoMove(const chess::Move &m);
        void updateLegalMoves();

        chess::Board m_board;
        std::stack<chess::Move> m_moveStack{};
        std::unordered_map<Square, std::unordered_set<Square>> m_legalMoves{};
        /// Every legal move in the current position, as the chess library generates them.
        chess::Movelist m_legalMoveList{};
    };
} // namespace csrt::domain

#endif //CHESSREPO_BOARD_H
