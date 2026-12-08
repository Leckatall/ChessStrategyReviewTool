/**
 * @file
 * The chess board: a position, the moves played to reach it and its legal moves.
 */

#ifndef CHESSREPO_BOARD_H
#define CHESSREPO_BOARD_H
#include <memory>
#include <unordered_set>
#include <vector>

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
     *
     * A board can be moved but not copied. A board that has been moved from can only be assigned
     * to or destroyed.
     */
    class Board {
    public:
        /** Creates a board at the starting position. */
        Board();
        ~Board();
        /** Takes over @p other's position and history. */
        Board(Board &&other) noexcept;
        /** Takes over @p other's position and history. */
        Board &operator=(Board &&other) noexcept;

        /**
         * Plays @p move, given in UCI notation, if it is legal in the current position.
         *
         * Castling is the king's two-square move (`e1g1`), and a promotion names its piece
         * (`e7e8q`).
         *
         * @returns false, leaving the position and its history unchanged, if the move is not
         *          legal.
         */
        bool playMove(const UCIMove &move);

        /**
         * Plays the plain move @p move if it is legal. A plain move can't castle, capture en
         * passant or promote, so those are refused; use playMove(const UCIMove &) for them.
         *
         * @returns false, leaving the position and its history unchanged, if the move is not
         *          legal.
         */
        bool playMove(const Move &move);

        /** Plays the plain move from @p from to @p to. The same as playMove(const Move &). */
        bool playMove(const Square &from, const Square &to) { return playMove(Move{from, to}); }

        /** The current position. */
        [[nodiscard]] FEN fen() const;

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
        [[nodiscard]] PieceType pieceAt(const Square &square) const;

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
        bool undoLastMove();

    private:
        /**
         * The board's state, held by the chess library and defined in board.cpp, so that the
         * library's header and names stay inside the domain.
         */
        struct Impl;
        std::unique_ptr<Impl> m_impl; ///< Never null, except in a board that was moved from.
    };
} // namespace csrt::domain

#endif //CHESSREPO_BOARD_H
