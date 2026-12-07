/**
 * @file
 * Builders for the repertoire data that several tests share.
 */

#include "repertoire_builders.h"

namespace csrt::test {
    domain::MoveData createTestMoveData() {
        return {{"a2a4"}, {10, 4, 2, 4}};
    }

    domain::RepertoireData createHeaderOnlyRepertoire() {
        domain::RepertoireData repertoire;
        repertoire.header.name = "Test Repertoire";
        repertoire.header.forWhite = true;
        repertoire.header.author = "Test Author";
        repertoire.header.description = "Test Description";
        repertoire.header.createdAt = std::chrono::time_point_cast<std::chrono::seconds>(
            std::chrono::system_clock::now());
        return repertoire;
    }

    domain::RepertoireData createTestRepertoire() {
        domain::RepertoireData repertoire(createHeaderOnlyRepertoire());
        domain::PositionNode node{
            domain::PositionKey(
                domain::FEN("rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq - 0 1")),
            {10, 4, 2, 4}};
        repertoire.data.addEdge(repertoire.data.rootKey(), node, domain::UCIMove("e2e4"), "");
        return repertoire;
    }
} // namespace csrt::test
