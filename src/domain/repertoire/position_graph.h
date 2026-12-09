/**
 * @file
 * The positions and moves of a chess repertoire.
 */

#ifndef CHESSREPO_POSITION_GRAPH_H
#define CHESSREPO_POSITION_GRAPH_H
#include <cstddef>
#include <optional>
#include <unordered_map>
#include <vector>

#include "explorer/position_moves.h"
#include "notation/position_key.h"
#include "notation/uci_move.h"

namespace csrt::domain {
    /**
     * Holds a repertoire's positions by key and the moves between them. Transpositions share a
     * node, and cycles are allowed. Every node is reachable from the starting position, which is
     * always present. Each node has at most one edge for any move, and each edge names the
     * position reached by playing that legal move from its source.
     */
    class PositionGraph {
    public:
        /** A legal move and the position it reaches. */
        struct Edge {
            UCIMove move;       ///< The move played from the source position.
            PositionKey target; ///< The key of the resulting position.

            /** Edges are equal when their moves and targets are equal. */
            bool operator==(const Edge &other) const = default;
        };

        /** A position's outgoing moves and its optional opening explorer snapshot. */
        struct Node {
            std::optional<PositionMoves> explorer; ///< The opening explorer's snapshot, if stored.
            std::vector<Edge> edges;               ///< Outgoing edges in insertion order.

            /** Nodes are equal when their snapshots and ordered edges are equal. */
            bool operator==(const Node &other) const = default;
        };

        /** Creates a graph containing only the starting position. */
        PositionGraph();

        /** Returns the starting position's key. */
        [[nodiscard]] const PositionKey &root() const noexcept;

        /** Returns whether the graph holds @p position. */
        [[nodiscard]] bool contains(const PositionKey &position) const;

        /**
         * Returns the node for @p position, or null if it is absent. The graph owns the node,
         * and the pointer is valid until the next removeMove() or assignment to the graph.
         */
        [[nodiscard]] const Node *node(const PositionKey &position) const;

        /** Returns the number of positions, including the root. */
        [[nodiscard]] std::size_t size() const noexcept;

        /**
         * Returns every position, each once, starting with the root and visiting breadth-first,
         * with each position's moves followed in the order they were added. The order depends only
         * on the moves and the order they were added in, so equal graphs list their positions in
         * the same order.
         */
        [[nodiscard]] std::vector<PositionKey> positions() const;

        /**
         * Adds the edge for @p move from @p from and creates its target node if needed. An
         * existing edge is kept in its original order and its target is returned.
         *
         * @returns the target's key, or no value if @p from is absent or @p move is illegal there.
         *          On failure the graph is unchanged.
         */
        std::optional<PositionKey> addMove(const PositionKey &from, const UCIMove &move);

        /**
         * Removes the edge for @p move from @p from, along with every node that becomes
         * unreachable from the root.
         *
         * @returns false if the edge does not exist, leaving the graph unchanged.
         */
        bool removeMove(const PositionKey &from, const UCIMove &move);

        /**
         * Stores @p explorer on the node matching its position key, replacing any old snapshot.
         *
         * @returns false if the node is absent, leaving the graph unchanged.
         */
        bool setExplorerData(const PositionMoves &explorer);

        /** Compares the root and all nodes, including their snapshots and ordered edges. */
        bool operator==(const PositionGraph &other) const = default;

    private:
        /**
         * Lists the positions the root can reach without crossing @p removed, in the order
         * positions() describes. A null @p removed crosses every edge.
         */
        [[nodiscard]] std::vector<PositionKey> reachableWithout(const Edge *removed) const;

        PositionKey m_root;
        std::unordered_map<PositionKey, Node> m_nodes;
    };
} // namespace csrt::domain

#endif //CHESSREPO_POSITION_GRAPH_H
