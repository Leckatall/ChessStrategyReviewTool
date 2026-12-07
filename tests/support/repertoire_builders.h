/**
 * @file
 * Builders for the repertoire data that several tests share. A test that uses them lists
 * repertoire_builders.cpp in its sources.
 */

#ifndef CHESSREPO_REPERTOIRE_BUILDERS_H
#define CHESSREPO_REPERTOIRE_BUILDERS_H
#include "repertoire/repertoire.h"
#include "types/collections.h"

/** The tests, one Qt Test class per file, and the support code they share. */
namespace csrt::test {
    /** Returns the move a2a4 with 10 games: 4 white wins, 2 draws and 4 black wins. */
    domain::MoveData createTestMoveData();
    /**
     * Returns a repertoire for white named "Test Repertoire", by "Test Author", with a description
     * and a creation time of now (whole seconds), and only the starting position in its graph.
     */
    domain::RepertoireData createHeaderOnlyRepertoire();

    /**
     * Returns the createHeaderOnlyRepertoire() repertoire with one move added from the starting
     * position: e2e4, to a position with 10 games (4 white wins, 2 draws, 4 black wins).
     */
    domain::RepertoireData createTestRepertoire();
} // namespace csrt::test

#endif //CHESSREPO_REPERTOIRE_BUILDERS_H
