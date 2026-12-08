/**
 * @file
 * The kinds of chess piece, and a piece standing on a square.
 */

#ifndef CHESSREPO_PIECE_H
#define CHESSREPO_PIECE_H

#include "notation/square.h"

namespace csrt::domain {
    /** A chess piece's colour and kind together, or None for no piece. */
    enum class PieceType {
        WhitePawn,   ///< A white pawn.
        WhiteKnight, ///< A white knight.
        WhiteBishop, ///< A white bishop.
        WhiteRook,   ///< A white rook.
        WhiteQueen,  ///< A white queen.
        WhiteKing,   ///< The white king.
        BlackPawn,   ///< A black pawn.
        BlackKnight, ///< A black knight.
        BlackBishop, ///< A black bishop.
        BlackRook,   ///< A black rook.
        BlackQueen,  ///< A black queen.
        BlackKing,   ///< The black king.
        None         ///< No piece: the square is empty.
    };

    /** A piece and the square it stands on, as Board::allPieces() lists them. */
    struct PieceData {
        PieceType type{}; ///< The piece; never PieceType::None in Board::allPieces().
        Square square;    ///< The square the piece stands on.
    };
} // namespace csrt::domain

#endif //CHESSREPO_PIECE_H
