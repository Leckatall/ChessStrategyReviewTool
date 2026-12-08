/**
 * @file
 * A chess move written in UCI notation.
 */

#ifndef CHESSREPO_UCI_MOVE_H
#define CHESSREPO_UCI_MOVE_H
#include <cstddef>
#include <string>

#include "square.h"

namespace csrt::domain {
    /**
     * A move in the long algebraic notation of the Universal Chess Interface (UCI): the origin
     * and target squares, then the promotion piece if any, such as `e2e4` or `e7e8q`. Castling
     * is the king's two-square move (`e1g1`).
     *
     * A move is checked when it is created and can't be changed afterwards, so every UCIMove
     * holds well-formed text. Read the text with value().
     */
    class UCIMove {
    public:
        /**
         * Creates the move @p move.
         *
         * @throws std::invalid_argument if @p move is not well-formed, as isValid() decides.
         */
        explicit UCIMove(std::string move);

        /**
         * Whether @p move is well-formed: two squares from `a1` to `h8`, then optionally `q`,
         * `r`, `b` or `n`. It checks the format, not whether the move is legal anywhere.
         */
        [[nodiscard]] static bool isValid(const std::string &move);

        /** The move's text, exactly as it was created. */
        [[nodiscard]] const std::string &value() const noexcept { return m_value; }

        /** The origin square, such as `e2`. */
        [[nodiscard]] Square from() const;

        /** The target square, such as `e4`. */
        [[nodiscard]] Square to() const;

        /** The promotion piece (`q`, `r`, `b` or `n`), or `'\0'` if the move doesn't promote. */
        [[nodiscard]] char promotion() const;

        /** Moves are equal when their texts are. */
        bool operator==(const UCIMove &other) const = default;

    private:
        /// The move's text; always well-formed.
        std::string m_value;
    };
} // namespace csrt::domain

namespace std {
    /** Hashes a domain::UCIMove by its value(), for use in unordered containers. */
    template<>
    struct hash<csrt::domain::UCIMove> {
        /** Returns the hash of @p uci's value(). */
        size_t operator()(const csrt::domain::UCIMove &uci) const noexcept;
    };
} // namespace std

#endif //CHESSREPO_UCI_MOVE_H
