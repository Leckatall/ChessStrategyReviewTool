/**
 * @file
 * Repertoires that several tests share. A test that uses them lists repertoires.cpp and
 * positions.cpp in its sources.
 */

#ifndef CHESSREPO_REPERTOIRES_H
#define CHESSREPO_REPERTOIRES_H

#include "notation/colour.h"
#include "repertoire/repertoire.h"

namespace csrt::test {
    /**
     * Returns a repertoire for @p colour with 1. e4 e5 2. Nf3 and 1. Nf3 e5 2. e4, which reach
     * the same position: six positions in all. The root holds startPosition() as its snapshot.
     */
    domain::Repertoire populatedRepertoire(domain::Colour colour);

    /** Returns populatedRepertoire() for @p colour with 2... Nc6 added from the transposition. */
    domain::Repertoire changedRepertoire(domain::Colour colour);

    /** Returns changedRepertoire() for @p colour with 3. Bb5 added after 2... Nc6. */
    domain::Repertoire changedAgainRepertoire(domain::Colour colour);
} // namespace csrt::test

#endif //CHESSREPO_REPERTOIRES_H
