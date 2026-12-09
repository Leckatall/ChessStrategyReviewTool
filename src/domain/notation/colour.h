/**
 * @file
 * The two sides of a chess game.
 */

#ifndef CHESSREPO_COLOUR_H
#define CHESSREPO_COLOUR_H

namespace csrt::domain {
    /** A side of a chess game. */
    enum class Colour {
        White, ///< The side that moves first.
        Black  ///< The side that moves second.
    };
} // namespace csrt::domain

#endif //CHESSREPO_COLOUR_H
