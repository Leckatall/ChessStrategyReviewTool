/**
 * @file
 * Tests the positions, moves and explorer snapshots stored by PositionGraph.
 */

#include <algorithm>
#include <cstddef>
#include <initializer_list>
#include <optional>
#include <vector>
#include <QtTest/QTest>

#include "chess/moves.h"
#include "notation/fen.h"
#include "repertoire/position_graph.h"
#include "support/positions.h"

using csrt::domain::FEN;
using csrt::domain::positionAfter;
using csrt::domain::PositionGraph;
using csrt::domain::PositionKey;
using csrt::domain::UCIMove;

namespace {
    /** Returns the key of the standard starting position. */
    PositionKey startKey() {
        return PositionKey(FEN::startingPosition());
    }

    /** Returns the key of the position described by @p fen. */
    PositionKey keyFromFen(const char *fen) {
        return PositionKey(FEN(fen));
    }

    /** Adds a line of UCI moves from @p from and returns its final key, or no value on failure. */
    std::optional<PositionKey> addLine(
        PositionGraph &graph,
        PositionKey from,
        std::initializer_list<const char *> moves) {
        for (const auto *move : moves) {
            const auto target = graph.addMove(from, UCIMove(move));
            if (!target)
                return std::nullopt;
            from = *target;
        }
        return from;
    }
} // namespace

namespace csrt::test {
    /** Tests how PositionGraph stores and prunes a repertoire's positions and moves. */
    class TestPositionGraph : public QObject {
        Q_OBJECT
    private slots:
        void startsWithOnlyRoot();
        void addsLegalMove();
        void rejectsIllegalMove();
        void rejectsMoveFromUnknownPosition();
        void addingExistingMoveLeavesGraphUnchanged();
        void transpositionsShareNode();
        void cycleReturnsToRoot();
        void edgesKeepInsertionOrder();
        void removesUnreachableLine();
        void keepsReachableTransposition();
        void prunesLineThatReturnsToRoot();
        void removesDisconnectedCycle();
        void removingMissingMoveLeavesGraphUnchanged();
        void storesExplorerDataByKey();
        void equalityIncludesSnapshotsAndEdgeOrder();
        void copiesAreIndependent();
        void positionsOfNewGraphIsRoot();
        void positionsVisitBreadthFirstInEdgeOrder();
        void positionsListTranspositionOnce();
        void positionsTerminateOnCycle();
        void positionsAfterRemovalMatchSurvivors();
    };

    /** A new graph contains only the starting position, with no moves or explorer snapshot. */
    void TestPositionGraph::startsWithOnlyRoot() {
        const PositionGraph graph;
        QCOMPARE(graph.root(), startKey());
        QCOMPARE(graph.size(), std::size_t{1});
        QVERIFY(graph.contains(startKey()));
        const auto *root = graph.node(startKey());
        QVERIFY(root);
        QVERIFY(root->edges.empty());
        QVERIFY(!root->explorer.has_value());
    }

    /** A legal move creates an edge and a node at the position reached by playing the move. */
    void TestPositionGraph::addsLegalMove() {
        PositionGraph graph;
        const UCIMove move("e2e4");
        const auto target = graph.addMove(graph.root(), move);
        QVERIFY(target);
        QCOMPARE(target, positionAfter(startKey(), move));
        const std::vector<PositionGraph::Edge> expected{{move, *target}};
        QCOMPARE(graph.node(graph.root())->edges, expected);
        QCOMPARE(graph.size(), std::size_t{2});
        QVERIFY(graph.contains(*target));
        QVERIFY(graph.node(*target));
    }

    /** An illegal move returns no target and leaves the graph unchanged. */
    void TestPositionGraph::rejectsIllegalMove() {
        PositionGraph graph;
        const PositionGraph before = graph;
        QVERIFY(!graph.addMove(graph.root(), UCIMove("e2e5")));
        QCOMPARE(graph, before);
    }

    /** A move from a position absent from the graph returns no target and changes nothing. */
    void TestPositionGraph::rejectsMoveFromUnknownPosition() {
        PositionGraph graph;
        const PositionGraph before = graph;
        const PositionKey afterPawnMove(afterE4());
        QVERIFY(!graph.contains(afterPawnMove));
        QVERIFY(!graph.node(afterPawnMove));
        QVERIFY(!graph.addMove(afterPawnMove, UCIMove("e7e5")));
        QCOMPARE(graph, before);
    }

    /** Adding an existing edge returns its target without adding an edge or changing its order. */
    void TestPositionGraph::addingExistingMoveLeavesGraphUnchanged() {
        PositionGraph graph;
        const UCIMove move("e2e4");
        const auto target = graph.addMove(graph.root(), move);
        QVERIFY(target);
        QVERIFY(graph.addMove(graph.root(), UCIMove("d2d4")));
        const PositionGraph before = graph;
        QCOMPARE(graph.addMove(graph.root(), move), target);
        QCOMPARE(graph, before);
    }

    /** Two move orders that reach the same position share a node. */
    void TestPositionGraph::transpositionsShareNode() {
        PositionGraph graph;
        const auto knightFirst = addLine(graph, graph.root(), {"g1f3", "e7e5", "e2e4"});
        const auto pawnFirst = addLine(graph, graph.root(), {"e2e4", "e7e5", "g1f3"});
        const auto expected = keyFromFen(
            "rnbqkbnr/pppp1ppp/8/4p3/4P3/5N2/PPPP1PPP/RNBQKB1R b KQkq - 0 2");
        QCOMPARE(knightFirst, std::optional(expected));
        QCOMPARE(pawnFirst, knightFirst);
        QCOMPARE(graph.size(), std::size_t{6});
    }

    /** Returning the knights to their starting squares creates an edge back to the root. */
    void TestPositionGraph::cycleReturnsToRoot() {
        PositionGraph graph;
        const auto beforeReturn = addLine(graph, graph.root(), {"g1f3", "g8f6", "f3g1"});
        QVERIFY(beforeReturn);
        const UCIMove returnMove("f6g8");
        QCOMPARE(graph.addMove(*beforeReturn, returnMove), std::optional(startKey()));
        QCOMPARE(graph.size(), std::size_t{4});
        const std::vector<PositionGraph::Edge> expected{{returnMove, startKey()}};
        QCOMPARE(graph.node(*beforeReturn)->edges, expected);
    }

    /** Outgoing edges appear in the order the moves were added. */
    void TestPositionGraph::edgesKeepInsertionOrder() {
        PositionGraph graph;
        const UCIMove first("g1f3");
        const UCIMove second("e2e4");
        const auto firstTarget = graph.addMove(graph.root(), first);
        const auto secondTarget = graph.addMove(graph.root(), second);
        QVERIFY(firstTarget);
        QVERIFY(secondTarget);
        const std::vector<PositionGraph::Edge>
            expected{{first, *firstTarget}, {second, *secondTarget}};
        QCOMPARE(graph.node(graph.root())->edges, expected);
    }

    /** Removing the only opening move prunes every position reached through it. */
    void TestPositionGraph::removesUnreachableLine() {
        PositionGraph graph;
        QVERIFY(addLine(graph, graph.root(), {"e2e4", "e7e5"}));
        QVERIFY(graph.removeMove(graph.root(), UCIMove("e2e4")));
        QCOMPARE(graph, PositionGraph());
    }

    /** Removing one move order prunes its exclusive positions and keeps the shared position. */
    void TestPositionGraph::keepsReachableTransposition() {
        PositionGraph graph;
        const auto afterE4E5 = addLine(graph, graph.root(), {"e2e4", "e7e5"});
        QVERIFY(afterE4E5);
        const auto shared = graph.addMove(*afterE4E5, UCIMove("g1f3"));
        QVERIFY(shared);
        PositionGraph knightLine;
        QCOMPARE(addLine(knightLine, knightLine.root(), {"g1f3", "e7e5", "e2e4"}), shared);
        QCOMPARE(addLine(graph, graph.root(), {"g1f3", "e7e5", "e2e4"}), shared);

        QVERIFY(graph.removeMove(graph.root(), UCIMove("e2e4")));
        QVERIFY(!graph.contains(PositionKey(afterE4())));
        QVERIFY(!graph.contains(*afterE4E5));
        QVERIFY(graph.contains(*shared));
        QCOMPARE(graph, knightLine);
    }

    /** A line's edge back to the root keeps none of its nodes after its first move is removed. */
    void TestPositionGraph::prunesLineThatReturnsToRoot() {
        PositionGraph graph;
        QCOMPARE(
            addLine(graph, graph.root(), {"g1f3", "g8f6", "f3g1", "f6g8"}),
            std::optional(startKey()));
        QVERIFY(graph.removeMove(graph.root(), UCIMove("g1f3")));
        QCOMPARE(graph, PositionGraph());
    }

    /** A cycle among non-root positions is pruned when its only connection to the root is cut. */
    void TestPositionGraph::removesDisconnectedCycle() {
        PositionGraph graph;
        const auto cycleStart = addLine(graph, graph.root(), {"e2e4", "e7e5"});
        QVERIFY(cycleStart);
        QCOMPARE(addLine(graph, *cycleStart, {"g1f3", "g8f6", "f3g1", "f6g8"}), cycleStart);
        QVERIFY(graph.removeMove(graph.root(), UCIMove("e2e4")));
        QCOMPARE(graph, PositionGraph());
    }

    /** Removing a move absent from its source node, or from an absent source, changes nothing. */
    void TestPositionGraph::removingMissingMoveLeavesGraphUnchanged() {
        PositionGraph graph;
        const PositionGraph before = graph;
        QVERIFY(!graph.removeMove(graph.root(), UCIMove("e2e4")));
        QVERIFY(!graph.removeMove(PositionKey(afterE4()), UCIMove("e7e5")));
        QCOMPARE(graph, before);
    }

    /** Explorer data is stored on its own position and rejected while that position is absent. */
    void TestPositionGraph::storesExplorerDataByKey() {
        PositionGraph graph;
        const auto rootData = startPosition();
        QVERIFY(graph.setExplorerData(rootData));
        QCOMPARE(graph.node(graph.root())->explorer, std::optional(rootData));

        const domain::PositionMoves otherData{PositionKey(afterE4()), E4_STATS, {}};
        const PositionGraph before = graph;
        QVERIFY(!graph.setExplorerData(otherData));
        QCOMPARE(graph, before);

        QCOMPARE(graph.addMove(graph.root(), UCIMove("e2e4")), std::optional(otherData.key));
        QVERIFY(graph.setExplorerData(otherData));
        QCOMPARE(graph.node(otherData.key)->explorer, std::optional(otherData));
        QCOMPARE(graph.node(graph.root())->explorer, std::optional(rootData));
    }

    /** Copies compare equal, and a different snapshot or edge order makes graphs unequal. */
    void TestPositionGraph::equalityIncludesSnapshotsAndEdgeOrder() {
        PositionGraph graph;
        QVERIFY(graph.addMove(graph.root(), UCIMove("e2e4")));
        QVERIFY(graph.addMove(graph.root(), UCIMove("d2d4")));
        PositionGraph copy = graph;
        QCOMPARE(copy, graph);
        QVERIFY(copy.setExplorerData(startPosition()));
        QVERIFY(copy != graph);

        PositionGraph reversed;
        QVERIFY(reversed.addMove(reversed.root(), UCIMove("d2d4")));
        QVERIFY(reversed.addMove(reversed.root(), UCIMove("e2e4")));
        QVERIFY(reversed != graph);
    }

    /** Adding a move to a copy leaves the original graph unchanged. */
    void TestPositionGraph::copiesAreIndependent() {
        const PositionGraph original;
        PositionGraph copy = original;
        QVERIFY(copy.addMove(copy.root(), UCIMove("e2e4")));
        QCOMPARE(original, PositionGraph());
        QCOMPARE(copy.size(), std::size_t{2});
    }

    /** A new graph lists only its root. */
    void TestPositionGraph::positionsOfNewGraphIsRoot() {
        const PositionGraph graph;
        const std::vector<PositionKey> expected{startKey()};
        QCOMPARE(graph.positions(), expected);
    }

    /**
     * Positions are listed breadth-first from the root, each position's moves followed in the
     * order they were added.
     */
    void TestPositionGraph::positionsVisitBreadthFirstInEdgeOrder() {
        PositionGraph graph;
        const auto afterE4E5 = addLine(graph, graph.root(), {"e2e4", "e7e5"});
        const auto afterD4 = graph.addMove(graph.root(), UCIMove("d2d4"));
        QVERIFY(afterE4E5);
        QVERIFY(afterD4);
        const auto afterNf3 = graph.addMove(*afterE4E5, UCIMove("g1f3"));
        QVERIFY(afterNf3);

        const std::vector<PositionKey>
            expected{startKey(), PositionKey(afterE4()), *afterD4, *afterE4E5, *afterNf3};
        QCOMPARE(graph.positions(), expected);
    }

    /** A position reached by two move orders is listed once. */
    void TestPositionGraph::positionsListTranspositionOnce() {
        PositionGraph graph;
        const auto viaD4 = addLine(graph, graph.root(), {"d2d4", "g8f6", "c2c4", "e7e6"});
        const auto viaC4 = addLine(graph, graph.root(), {"c2c4", "e7e6", "d2d4", "g8f6"});
        QVERIFY(viaD4);
        QCOMPARE(viaC4, viaD4);

        const auto positions = graph.positions();
        QCOMPARE(positions.size(), graph.size());
        QCOMPARE(std::ranges::count(positions, *viaD4), std::ptrdiff_t{1});
    }

    /** A line that returns to the root lists every position once. */
    void TestPositionGraph::positionsTerminateOnCycle() {
        PositionGraph graph;
        QCOMPARE(
            addLine(graph, graph.root(), {"g1f3", "g8f6", "f3g1", "f6g8"}),
            std::optional(startKey()));

        const auto positions = graph.positions();
        QCOMPARE(positions.size(), graph.size());
        QCOMPARE(positions.front(), startKey());
        for (const auto &position : positions)
            QCOMPARE(std::ranges::count(positions, position), std::ptrdiff_t{1});
    }

    /** After a removal prunes a line, the positions listed are exactly those that remain. */
    void TestPositionGraph::positionsAfterRemovalMatchSurvivors() {
        PositionGraph graph;
        QVERIFY(addLine(graph, graph.root(), {"e2e4", "e7e5"}));
        QVERIFY(addLine(graph, graph.root(), {"d2d4", "d7d5"}));
        QVERIFY(graph.removeMove(graph.root(), UCIMove("e2e4")));

        const auto positions = graph.positions();
        QCOMPARE(positions.size(), graph.size());
        QCOMPARE(positions.size(), std::size_t{3});
        for (const auto &position : positions)
            QVERIFY(graph.contains(position));
    }
} // namespace csrt::test

QTEST_APPLESS_MAIN(csrt::test::TestPositionGraph)
#include "test_position_graph.moc"
