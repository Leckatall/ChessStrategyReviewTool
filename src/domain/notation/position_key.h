/**
 * @file
 * The identity of a position, whatever move number it is reached at.
 */

#ifndef CHESSREPO_POSITION_KEY_H
#define CHESSREPO_POSITION_KEY_H
#include <cstddef>
#include <string>

#include "fen.h"

namespace csrt::domain {
    /**
     * Identifies a position by its piece placement, side to move, castling rights and en passant
     * square, ignoring the half-move clock and the move number.
     *
     * A position reached by another move order, or again at a later move, has the same key. Use
     * it to look a position up, as the opening explorer's cache does.
     */
    class PositionKey {
    public:
        /** Creates the key of the position @p fen. */
        explicit PositionKey(const FEN &fen);

        /**
         * The key as text: the first four fields of the FEN it was made from, separated by single
         * spaces, such as `rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq -`.
         */
        [[nodiscard]] const std::string &value() const noexcept { return m_value; }

        /** Keys are equal when their positions are, whatever their clocks. */
        bool operator==(const PositionKey &other) const = default;

    private:
        std::string m_value;
    };
} // namespace csrt::domain

namespace std {
    /** Hashes a domain::PositionKey by its value(), for use in unordered containers. */
    template<>
    struct hash<csrt::domain::PositionKey> {
        /** Returns the hash of @p key's value(). */
        size_t operator()(const csrt::domain::PositionKey &key) const noexcept {
            return hash<string>{}(key.value());
        }
    };
} // namespace std

#endif //CHESSREPO_POSITION_KEY_H
