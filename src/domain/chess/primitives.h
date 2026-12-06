//
// Created by Lecka on 19/09/2025.
//

#ifndef CHESSREPO_PRIMITIVES_H
#define CHESSREPO_PRIMITIVES_H
#include <qmetatype.h>

#include "chess.hpp"

namespace csrt::domain {
    /** The number of files (columns) on the board. */
    inline constexpr int FILE_COUNT = 8;

    /** The number of ranks (rows) on the board. */
    inline constexpr int RANK_COUNT = 8;

    /** The number of squares on the board, which is also the id of the null square. */
    inline constexpr int SQUARE_COUNT = FILE_COUNT * RANK_COUNT;

    struct Square {
        int mId = SQUARE_COUNT; // NULL SQUARE

        int rank() const { return (mId / FILE_COUNT) + 1; }

        int file() const { return (mId % FILE_COUNT) + 1; }

        Square() = default;

        Square(const int file, const int rank)
            : mId(((rank - 1) * FILE_COUNT) + (file - 1)) {}

        Square(const chess::Square square) { mId = square.index(); }

        explicit Square(const int id)
            : mId(id) {}
        bool operator==(const Square &other) const { return mId == other.mId; }
        bool operator<(const Square &other) const { return mId < other.mId; }

        operator bool() const { return mId != 0; }
        operator std::string() const {
            return static_cast<char>('a' + (file() - 1)) + std::to_string(rank());
        }

        chess::Square toChessLib() const {
            return chess::Square(chess::File(file() - 1), chess::Rank(rank() - 1));
        }
    };
    struct Move {
        Square from;
        Square to;
        Move() = default;
        Move(const Square &from, const Square &to)
            : from(from),
              to(to) {}
        chess::Move toChessLib() const {
            return chess::Move::make(from.toChessLib(), to.toChessLib());
        }
        // UCIMove toUCI() const {
        //     // Warning doesn't handle promotions just using for testing
        //     return UCIMove(std::string(from) + std::string(to));
        // }
    };
} // namespace csrt::domain
namespace std {
    template<>
    struct hash<csrt::domain::Square> {
        size_t operator()(const csrt::domain::Square &k) const noexcept {
            return hash<int>{}(k.file()) ^ hash<int>{}(k.rank());
        }
    };
    template<>
    struct hash<csrt::domain::Move> {
        size_t operator()(const csrt::domain::Move &k) const noexcept {
            return hash<csrt::domain::Square>{}(k.from) ^ hash<csrt::domain::Square>{}(k.to);
        }
    };

} // namespace std
Q_DECLARE_METATYPE(csrt::domain::Square)
Q_DECLARE_METATYPE(csrt::domain::Move)

#endif //CHESSREPO_PRIMITIVES_H