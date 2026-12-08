//
// Created by Lecka on 19/09/2025.
//

#ifndef CHESSREPO_PRIMITIVES_H
#define CHESSREPO_PRIMITIVES_H
#include <cstddef>
#include <functional>
#include <string>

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

        explicit Square(const int id)
            : mId(id) {}
        bool operator==(const Square &other) const { return mId == other.mId; }
        bool operator<(const Square &other) const { return mId < other.mId; }

        /** Whether this is a square of the board: false only for the null square. */
        explicit operator bool() const { return mId != SQUARE_COUNT; }
        operator std::string() const {
            return static_cast<char>('a' + (file() - 1)) + std::to_string(rank());
        }
    };
    struct Move {
        Square from;
        Square to;
        Move() = default;
        Move(const Square &from, const Square &to)
            : from(from),
              to(to) {}
    };
} // namespace csrt::domain
namespace std {
    template<>
    struct hash<csrt::domain::Square> {
        size_t operator()(const csrt::domain::Square &k) const noexcept {
            return hash<int>{}(k.mId);
        }
    };
    template<>
    struct hash<csrt::domain::Move> {
        /**
         * Reads the two square ids as the digits of a two-digit number in base 65, so every pair
         * of squares gets its own hash. Ids run from 0 to 64 (the null square), hence 65.
         */
        size_t operator()(const csrt::domain::Move &k) const noexcept {
            constexpr size_t ID_COUNT = csrt::domain::SQUARE_COUNT + 1;
            return (static_cast<size_t>(k.from.mId) * ID_COUNT) + static_cast<size_t>(k.to.mId);
        }
    };

} // namespace std

#endif //CHESSREPO_PRIMITIVES_H