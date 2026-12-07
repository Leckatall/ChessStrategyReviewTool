/**
 * @file
 * A chess position written in Forsyth–Edwards Notation.
 */

#ifndef CHESSREPO_FEN_H
#define CHESSREPO_FEN_H
#include <string>
#include <vector>

namespace csrt::domain {
    /**
     * A chess position in Forsyth–Edwards Notation (FEN), such as
     * `rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1`.
     *
     * A FEN is checked when it is created and can't be changed afterwards, so every FEN holds
     * well-formed text. Read the text with value().
     */
    class FEN {
    public:
        /**
         * Creates the FEN @p fen.
         *
         * @throws std::invalid_argument if @p fen is not well-formed, as isValid() decides.
         */
        explicit FEN(std::string fen);

        /**
         * Whether @p fen is well-formed: eight ranks of pieces and empty-square counts, then the
         * side to move, castling rights, en passant square, half-move clock and move number,
         * separated by single spaces. It checks the format, not whether the position is legal.
         */
        [[nodiscard]] static bool isValid(const std::string &fen);

        /** The standard starting position. */
        static FEN startingPosition();

        /** A board with no pieces on it, White to move. */
        static FEN emptyBoard();

        /** The FEN's text, exactly as it was created. */
        [[nodiscard]] const std::string &value() const noexcept { return m_value; }

        /** The piece placement field, such as `rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR`. */
        [[nodiscard]] std::string boardState() const;

        /** The side to move: `w` or `b`. */
        [[nodiscard]] std::string activeColor() const;

        /** The castling rights: some of `KQkq` in that order, or `-` for none. */
        [[nodiscard]] std::string castlingRights() const;

        /** The en passant target square, such as `e3`, or `-` for none. */
        [[nodiscard]] std::string enPassantTarget() const;

        /** The half-move clock: half-moves since the last capture or pawn move. */
        [[nodiscard]] int halfmoveClock() const;

        /** The full move number, which starts at 1 and increases after each Black move. */
        [[nodiscard]] int fullmoveNumber() const;

        /** FENs are equal when their texts are, move counters included. */
        bool operator==(const FEN &other) const = default;

    private:
        /// The text's six space-separated fields, in order.
        [[nodiscard]] std::vector<std::string> components() const;

        /// The FEN's text; always well-formed.
        std::string m_value;
    };
} // namespace csrt::domain

#endif //CHESSREPO_FEN_H
