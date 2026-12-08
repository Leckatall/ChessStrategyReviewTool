/**
 * @file
 * Arrows drawn on the board, and what each is for.
 */

#ifndef CHESSREPO_ARROW_H
#define CHESSREPO_ARROW_H

#include "notation/square.h"

namespace csrt::domain {
    /** An arrow drawn on the board from one square to another. */
    struct Arrow {
        /** What an arrow on the board is for. The board's style chooses how each kind looks. */
        enum class Kind {
            Default ///< An arrow the user drew.
        };

        Square from;               ///< The square the arrow starts on.
        Square to;                 ///< The square the arrow points to.
        Kind kind = Kind::Default; ///< What the arrow is for.

        /** Arrows are equal when they join the same squares and are of the same kind. */
        bool operator==(const Arrow &) const = default;
    };
} // namespace csrt::domain

#endif //CHESSREPO_ARROW_H
