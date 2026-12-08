/**
 * @file
 * Arrows drawn on the board, and what each is for.
 */

#ifndef CHESSREPO_ARROW_H
#define CHESSREPO_ARROW_H

#include "types/square.h"

namespace csrt::domain {
    /** What an arrow on the board is for. The board's style chooses how each kind looks. */
    enum class ArrowKind {
        Default ///< An arrow the user drew.
    };

    /** An arrow drawn on the board from one square to another. */
    struct Arrow {
        Square from;                         ///< The square the arrow starts on.
        Square to;                           ///< The square the arrow points to.
        ArrowKind kind = ArrowKind::Default; ///< What the arrow is for.

        /** Arrows are equal when they join the same squares and are of the same kind. */
        bool operator==(const Arrow &) const = default;
    };
} // namespace csrt::domain

#endif //CHESSREPO_ARROW_H
