/**
 * @file
 * Named squares for the tests that address squares on a board. Header-only.
 */

#ifndef CHESSREPO_SQUARES_H
#define CHESSREPO_SQUARES_H
#include "notation/square.h"

namespace csrt::test {
    /// The a8 square, top left when the board is not flipped.
    inline constexpr domain::Square A8{"a8"};
    /// The h1 square, top left when the board is flipped.
    inline constexpr domain::Square H1{"h1"};
    /// The e1 square.
    inline constexpr domain::Square E1{"e1"};
    /// The e2 square.
    inline constexpr domain::Square E2{"e2"};
    /// The e3 square.
    inline constexpr domain::Square E3{"e3"};
    /// The e4 square.
    inline constexpr domain::Square E4{"e4"};
    /// The e5 square.
    inline constexpr domain::Square E5{"e5"};
    /// The e6 square.
    inline constexpr domain::Square E6{"e6"};
    /// The e7 square.
    inline constexpr domain::Square E7{"e7"};
    /// The e8 square.
    inline constexpr domain::Square E8{"e8"};
    /// The f1 square.
    inline constexpr domain::Square F1{"f1"};
    /// The f3 square.
    inline constexpr domain::Square F3{"f3"};
    /// The g1 square.
    inline constexpr domain::Square G1{"g1"};
    /// The g8 square.
    inline constexpr domain::Square G8{"g8"};
    /// The h3 square.
    inline constexpr domain::Square H3{"h3"};
    /// The h7 square.
    inline constexpr domain::Square H7{"h7"};
} // namespace csrt::test

#endif //CHESSREPO_SQUARES_H
