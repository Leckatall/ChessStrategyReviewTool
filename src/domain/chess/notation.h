/**
 * @file
 * Chess notation: writing a move in standard algebraic notation (SAN).
 */

#ifndef CHESSREPO_NOTATION_H
#define CHESSREPO_NOTATION_H
#include <optional>
#include <string>

#include "types/fen.h"
#include "types/uci_move.h"

namespace csrt::domain {
    /**
     * The move @p move in standard algebraic notation (SAN) in @p position, such as `Nf3`, `O-O`
     * or `e8=Q+`.
     *
     * @returns no value if the chess library rejects @p position or @p move isn't legal in it.
     */
    [[nodiscard]] std::optional<std::string> san(const FEN &position, const UCIMove &move);
} // namespace csrt::domain

#endif //CHESSREPO_NOTATION_H
