//
// Created by Lecka on 18/09/2025.
//

#include "position_graph.h"

#include <deque>
#include <ranges>
#include <span>

#include "utils/chess.h"

namespace csrt::domain {
    PositionGraph::PositionGraph(const PositionNode &root)
        : m_rootKey(root.key) {
        addNode(root);
    }

    PositionGraph::PositionGraph(const PositionKey &rootKey, const PositionStats &rootStats)
        : m_rootKey(rootKey) {
        addNode(rootKey, rootStats);
    }

    const PositionNode *PositionGraph::node(const PositionKey &key) const {
        if (const auto it = m_nodes.find(key); it != m_nodes.end())
            return it->second;
        return nullptr;
    }

    PositionNode *PositionGraph::node(const PositionKey &key) {
        if (const auto it = m_nodes.find(key); it != m_nodes.end())
            return it->second;
        return nullptr;
    }

    void PositionGraph::addNode(const PositionNode &node) {
        m_nodes[node.key] = new PositionNode(node);
    }
    void PositionGraph::addNode(const PositionKey &key, const PositionStats &stats) {
        m_nodes[key] = new PositionNode(key, stats);
    }
    // Utility methods
    bool PositionGraph::hasNode(const PositionKey &key) const {
        return m_nodes.contains(key);
    }

    void PositionGraph::ensureNode(const PositionNode &node) {
        if (hasNode(node.key))
            return;
        addNode(node);
    }

    void PositionGraph::ensureNode(const PositionKey &key, PositionStats stats) {
        if (hasNode(key))
            return;
        addNode(key, stats);
    }

    size_t PositionGraph::nodeCount() const {
        return m_nodes.size();
    }

    const PositionKey &PositionGraph::rootKey() const {
        return m_rootKey;
    }

    // Add edge between existing nodes
    bool PositionGraph::addEdgeToNodes(
        const PositionKey &from,
        const PositionKey &to,
        const UCIMove &move,
        std::string comment) {
        auto *fromNode = node(from);
        if (!fromNode || !hasNode(to)) {
            return false;
        }

        return fromNode->addEdge({move, to, std::move(comment)});
        ;
    }

    bool PositionGraph::addEdge(
        const PositionKey &from,
        const PositionNode &to,
        const UCIMove &move,
        std::string comment) {
        if (!node(from))
            return false;
        ensureNode(to);
        return addEdgeToNodes(from, to.key, move, std::move(comment));
    }

    bool PositionGraph::addMoveFromNode(
        const PositionKey &from,
        const UCIMove &move,
        const PositionStats &toStats,
        std::string comment) {
        auto *fromNode = node(from);
        if (!fromNode)
            return false;
        const auto toFEN = utils::resultOfMove(from.fen(), move);
        const PositionKey toKey(toFEN, from.policy());
        ensureNode(toKey, toStats);
        return fromNode->addEdge({move, toKey, std::move(comment)});
    }

    // Get edges from a position
    std::span<const MoveEdge> PositionGraph::edges(const PositionKey &key) const {
        // Old vector implementation
        // static const std::vector<MoveEdge> kEmpty;
        // const auto* found = node(key);
        // return found ? found->edges : kEmpty;
        const auto *found = node(key);
        return found ? std::span(found->edges) : std::span<const MoveEdge>();
    }

    PositionStats PositionGraph::moveStats(const PositionKey &from, const UCIMove &move) const {
        const auto origin = node(from);
        if (!origin)
            return {};
        const auto moveEdge = origin->findMove(move);
        if (!moveEdge)
            return {};

        return stats(*moveEdge);
    }

    PositionStats PositionGraph::stats(const MoveEdge &moveEdge) const {
        const auto target = node(moveEdge.target);
        if (!target)
            return {};
        return target->stats;
    }

    std::vector<PositionNode> PositionGraph::nodes() const {
        std::vector<PositionNode> result;
        result.reserve(m_nodes.size());
        for (const auto &node : m_nodes | std::views::values) {
            result.push_back(*node);
        }
        return result;
    }

    PositionGraph PositionGraph::subGraph(PositionKey from) {
        PositionGraph result(from, node(from)->stats);
        for (const auto &edge : edges(from)) {
            result << subGraph(edge.target);
            result.addEdgeToNodes(from, edge.target, edge.uci, edge.comment.value());
        }
        return result;
    }

    PositionGraph PositionGraph::line(const PositionKey &from, std::deque<UCIMove> &moves) {
        const auto *fromNode = node(from);
        if (!fromNode)
            return {};
        PositionGraph lineGraph(from, fromNode->stats);
        if (moves.empty())
            return lineGraph;
        const auto firstMove = moves.front();
        moves.pop_front();
        const auto *moveEdge = fromNode->findMove(firstMove);
        if (!moveEdge)
            return lineGraph;
        lineGraph << line(moveEdge->target, moves);
        lineGraph.addEdgeToNodes(from, moveEdge->target, moveEdge->uci, moveEdge->comment.value());
        return lineGraph;
    }

    bool PositionGraph::operator==(const PositionGraph &other) const {
        if (this->m_rootKey != other.m_rootKey)
            return false;
        if (this->m_nodes.size() != other.m_nodes.size())
            return false;
        for (const auto &[positionKey, node] : m_nodes) {
            if (!other.m_nodes.contains(positionKey))
                return false;
            if (node->stats != other.m_nodes.at(positionKey)->stats)
                return false;
        }
        return true;
    }

    void PositionGraph::operator<<(const PositionGraph &other) {
        for (const auto &[k, v] : other.m_nodes) {
            const auto existing = m_nodes.find(k);
            if (existing == m_nodes.end()) {
                m_nodes[k] = v;
                continue;
            }
            for (const auto &edge : v->edges) {
                // Avoid duplicate edges
                if (!existing->second->findMove(edge.uci)) {
                    existing->second->addEdge(edge);
                }
            }
            existing->second->stats = v->stats;
        }
    }
} // namespace csrt::domain
