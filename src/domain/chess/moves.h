/**
 * @file
 * Chess moves on positions: where a move leads and how it is written.
 */

#ifndef CHESSREPO_MOVES_H
#define CHESSREPO_MOVES_H
#include <optional>
#include <string>

#include "notation/position_key.h"
#include "notation/uci_move.h"

namespace csrt::domain {
    /**
     * The move @p move in standard algebraic notation (SAN) in @p position, such as `Nf3`, `O-O`
     * or `e8=Q+`.
     *
     * @returns no value if @p position cannot be loaded, lacks one king per side, or @p move
     *          isn't legal in it.
     */
    [[nodiscard]] std::optional<std::string> san(const PositionKey &position, const UCIMove &move);

    /**
     * The key of the position reached by playing @p move from @p position. The result keeps an
     * en passant square only when a capture is legal.
     *
     * @returns no value if @p position cannot be loaded, lacks one king per side, or @p move
     *          isn't legal in it.
     */
    [[nodiscard]] std::optional<PositionKey> positionAfter(
        const PositionKey &position,
        const UCIMove &move);
} // namespace csrt::domain

#endif //CHESSREPO_MOVES_H
