/**
 * @file
 * Repertoires that several tests share.
 */

#include "repertoires.h"

#include <initializer_list>
#include <QtGlobal>

#include "notation/position_key.h"
#include "notation/uci_move.h"
#include "positions.h"

namespace {
    /**
     * Adds @p moves, in UCI, to @p graph as one line from the root, asserting each is legal.
     * Moves already in the graph are followed without change.
     *
     * @returns the key of the position the line ends in.
     */
    csrt::domain::PositionKey addLine(
        csrt::domain::PositionGraph &graph,
        std::initializer_list<const char *> moves) {
        csrt::domain::PositionKey position = graph.root();
        for (const char *move : moves) {
            const auto target = graph.addMove(position, csrt::domain::UCIMove(move));
            Q_ASSERT(target.has_value());
            position = *target;
        }
        return position;
    }
} // namespace

namespace csrt::test {
    domain::Repertoire populatedRepertoire(const domain::Colour colour) {
        domain::Repertoire repertoire{colour, domain::PositionGraph{}};
        addLine(repertoire.graph, {"e2e4", "e7e5", "g1f3"});
        addLine(repertoire.graph, {"g1f3", "e7e5", "e2e4"});
        [[maybe_unused]] const bool stored = repertoire.graph.setExplorerData(startPosition());
        Q_ASSERT(stored);
        return repertoire;
    }

    domain::Repertoire changedRepertoire(const domain::Colour colour) {
        domain::Repertoire repertoire = populatedRepertoire(colour);
        addLine(repertoire.graph, {"e2e4", "e7e5", "g1f3", "b8c6"});
        return repertoire;
    }

    domain::Repertoire changedAgainRepertoire(const domain::Colour colour) {
        domain::Repertoire repertoire = changedRepertoire(colour);
        addLine(repertoire.graph, {"e2e4", "e7e5", "g1f3", "b8c6", "f1b5"});
        return repertoire;
    }
} // namespace csrt::test
