/**
 * @file
 * A player's repertoire for one side.
 */

#ifndef CHESSREPO_REPERTOIRE_H
#define CHESSREPO_REPERTOIRE_H

#include "notation/colour.h"
#include "position_graph.h"

namespace csrt::domain {
    /**
     * The moves a player has chosen to play from one side, with the opening explorer snapshots
     * saved for its positions. A value: copies are independent, and repertoires with equal
     * contents compare equal.
     */
    struct Repertoire {
        Colour colour = Colour::White; ///< The side the player plays.
        PositionGraph graph;           ///< The recorded positions, moves and snapshots.

        /** Repertoires are equal when their colours and graphs are equal. */
        bool operator==(const Repertoire &other) const = default;
    };
} // namespace csrt::domain

#endif //CHESSREPO_REPERTOIRE_H
