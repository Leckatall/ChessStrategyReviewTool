/**
 * @file
 * Named squares for the tests that address squares on a board. Header-only.
 */

#ifndef CHESSREPO_SQUARES_H
#define CHESSREPO_SQUARES_H
#include "chess/primitives.h"

namespace csrt::test {
    /// The a8 square, top left when the board is not flipped.
    inline const domain::Square A8(1, 8);
    /// The h1 square, top left when the board is flipped.
    inline const domain::Square H1(8, 1);
    /// The e1 square.
    inline const domain::Square E1(5, 1);
    /// The e2 square.
    inline const domain::Square E2(5, 2);
    /// The e3 square.
    inline const domain::Square E3(5, 3);
    /// The e4 square.
    inline const domain::Square E4(5, 4);
    /// The e5 square.
    inline const domain::Square E5(5, 5);
    /// The e6 square.
    inline const domain::Square E6(5, 6);
    /// The e7 square.
    inline const domain::Square E7(5, 7);
    /// The e8 square.
    inline const domain::Square E8(5, 8);
    /// The f1 square.
    inline const domain::Square F1(6, 1);
    /// The f3 square.
    inline const domain::Square F3(6, 3);
    /// The g1 square.
    inline const domain::Square G1(7, 1);
    /// The g8 square.
    inline const domain::Square G8(7, 8);
    /// The h3 square.
    inline const domain::Square H3(8, 3);
    /// The h7 square.
    inline const domain::Square H7(8, 7);
} // namespace csrt::test

#endif //CHESSREPO_SQUARES_H
