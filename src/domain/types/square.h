/**
 * @file
 * A square of the chess board, and the board's dimensions.
 */

#ifndef CHESSREPO_SQUARE_H
#define CHESSREPO_SQUARE_H
#include <compare>
#include <cstddef>
#include <functional>
#include <stdexcept>
#include <string>
#include <string_view>

namespace csrt::domain {
    /** The number of files (columns) on the board. */
    inline constexpr int FILE_COUNT = 8;

    /** The number of ranks (rows) on the board. */
    inline constexpr int RANK_COUNT = 8;

    /** The number of squares on the board. */
    inline constexpr int SQUARE_COUNT = FILE_COUNT * RANK_COUNT;

    /**
     * One of the 64 squares of the board, such as `e4`.
     *
     * Files and ranks count from 0: file 0 is the a-file and rank 0 is White's first rank. A
     * square's index() is rank × 8 + file, from 0 for a1 to 63 for h8.
     *
     * A square is checked when it is created and can't be changed afterwards, so every Square is
     * on the board. There is no empty square: where a square may be missing, use
     * `std::optional<Square>`.
     */
    class Square {
    public:
        /**
         * Creates the square on @p file and @p rank, both counted from 0.
         *
         * @throws std::invalid_argument if either is outside 0 to 7.
         */
        constexpr Square(const int file, const int rank)
            : m_index(checkedIndex(file, rank)) {}

        /**
         * Creates the square named @p name, such as `e4`.
         *
         * @throws std::invalid_argument if @p name is not a square's name, as isValid() decides.
         */
        explicit constexpr Square(const std::string_view name)
            : m_index(checkedIndex(name)) {}

        /**
         * The square with index @p index, from 0 for a1 to 63 for h8.
         *
         * @throws std::invalid_argument if @p index is outside 0 to 63.
         */
        [[nodiscard]] static constexpr Square fromIndex(const int index) {
            if (index < 0 || index >= SQUARE_COUNT) {
                throw std::invalid_argument("Square off the board: index " + std::to_string(index));
            }
            return {index % FILE_COUNT, index / FILE_COUNT};
        }

        /**
         * Whether @p name is a square's name: a lower-case file letter from `a` to `h`, then a
         * rank digit from `1` to `8`, and nothing else.
         */
        [[nodiscard]] static constexpr bool isValid(const std::string_view name) {
            return name.size() == 2 && isOnBoard(name[0] - 'a', name[1] - '1');
        }

        /** The square's file, from 0 for the a-file to 7 for the h-file. */
        [[nodiscard]] constexpr int file() const { return m_index % FILE_COUNT; }

        /** The square's rank, from 0 for the first rank to 7 for the eighth. */
        [[nodiscard]] constexpr int rank() const { return m_index / FILE_COUNT; }

        /** The square's index, rank × 8 + file: 0 for a1, 63 for h8. */
        [[nodiscard]] constexpr int index() const { return m_index; }

        /** The square's name, such as `e4`. */
        [[nodiscard]] std::string name() const {
            return {static_cast<char>('a' + file()), static_cast<char>('1' + rank())};
        }

        /** Squares are equal when they are the same square, and ordered by index(). */
        constexpr auto operator<=>(const Square &other) const = default;

    private:
        /// Whether @p file and @p rank, counted from 0, are on the board.
        static constexpr bool isOnBoard(const int file, const int rank) {
            return file >= 0 && file < FILE_COUNT && rank >= 0 && rank < RANK_COUNT;
        }

        /// The index of the square on @p file and @p rank; throws if it is off the board.
        static constexpr int checkedIndex(const int file, const int rank) {
            if (!isOnBoard(file, rank)) {
                throw std::invalid_argument(
                    "Square off the board: file " + std::to_string(file) + ", rank " +
                    std::to_string(rank));
            }
            return (rank * FILE_COUNT) + file;
        }

        /// The index of the square named @p name; throws if it is not a square's name.
        static constexpr int checkedIndex(const std::string_view name) {
            if (!isValid(name)) {
                throw std::invalid_argument("Invalid square: " + std::string(name));
            }
            return checkedIndex(name[0] - 'a', name[1] - '1');
        }

        /// The square's index, rank × 8 + file; always from 0 to 63.
        int m_index;
    };
} // namespace csrt::domain

namespace std {
    /** Hashes a domain::Square by its index(), for use in unordered containers. */
    template<>
    struct hash<csrt::domain::Square> {
        /** Returns the hash of @p square's index(). */
        size_t operator()(const csrt::domain::Square &square) const noexcept {
            return hash<int>{}(square.index());
        }
    };
} // namespace std

#endif //CHESSREPO_SQUARE_H
