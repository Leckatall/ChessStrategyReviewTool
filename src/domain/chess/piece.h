//
// Created by Lecka on 23/09/2025.
//

#ifndef CHESSREPO_PIECE_H
#define CHESSREPO_PIECE_H
#include <string>
#include <unordered_map>

#include "types/square.h"

namespace csrt::domain {
    enum class PieceType {
        WhitePawn,
        WhiteKnight,
        WhiteBishop,
        WhiteRook,
        WhiteQueen,
        WhiteKing,
        BlackPawn,
        BlackKnight,
        BlackBishop,
        BlackRook,
        BlackQueen,
        BlackKing,
        None
    };

    inline PieceType pieceTypeFactory(const std::string &pieceStr) {
        std::unordered_map<std::string, PieceType> libToDomain{
            {"P", PieceType::WhitePawn},
            {"N", PieceType::WhiteKnight},
            {"B", PieceType::WhiteBishop},
            {"R", PieceType::WhiteRook},
            {"Q", PieceType::WhiteQueen},
            {"K", PieceType::WhiteKing},
            {"p", PieceType::BlackPawn},
            {"n", PieceType::BlackKnight},
            {"b", PieceType::BlackBishop},
            {"r", PieceType::BlackRook},
            {"q", PieceType::BlackQueen},
            {"k", PieceType::BlackKing},
            {".", PieceType::None}};
        return libToDomain.at(pieceStr);
    }

    struct PieceData {
        PieceType type{};
        Square square;
    };
} // namespace csrt::domain

#endif //CHESSREPO_PIECE_H