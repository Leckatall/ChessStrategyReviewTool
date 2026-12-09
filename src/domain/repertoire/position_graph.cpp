#include "position_graph.h"

#include <algorithm>
#include <cstddef>
#include <unordered_set>
#include <vector>

#include "chess/moves.h"
#include "notation/fen.h"

namespace csrt::domain {
    PositionGraph::PositionGraph()
        : m_root(FEN::startingPosition()) {
        m_nodes.try_emplace(m_root);
    }

    const PositionKey &PositionGraph::root() const noexcept {
        return m_root;
    }

    bool PositionGraph::contains(const PositionKey &position) const {
        return m_nodes.contains(position);
    }

    const PositionGraph::Node *PositionGraph::node(const PositionKey &position) const {
        const auto it = m_nodes.find(position);
        return it == m_nodes.end() ? nullptr : &it->second;
    }

    std::size_t PositionGraph::size() const noexcept {
        return m_nodes.size();
    }

    std::vector<PositionKey> PositionGraph::positions() const {
        return reachableWithout(nullptr);
    }

    std::optional<PositionKey> PositionGraph::addMove(
        const PositionKey &from,
        const UCIMove &move) {
        const auto source = m_nodes.find(from);
        if (source == m_nodes.end())
            return std::nullopt;

        auto &edges = source->second.edges;
        const auto existing = std::ranges::find(edges, move, &Edge::move);
        if (existing != edges.end())
            return existing->target;

        auto target = positionAfter(from, move);
        if (!target)
            return std::nullopt;

        const auto [targetNode, inserted] = m_nodes.try_emplace(*target);
        try {
            edges.push_back(Edge{move, *target});
        } catch (...) {
            if (inserted)
                m_nodes.erase(targetNode);
            throw;
        }
        return target;
    }

    bool PositionGraph::removeMove(const PositionKey &from, const UCIMove &move) {
        const auto source = m_nodes.find(from);
        if (source == m_nodes.end())
            return false;

        auto &edges = source->second.edges;
        const auto edge = std::ranges::find(edges, move, &Edge::move);
        if (edge == edges.end())
            return false;

        const auto reachableKeys = reachableWithout(&*edge);
        const std::unordered_set<PositionKey> reachable(reachableKeys.begin(), reachableKeys.end());
        edges.erase(edge);
        std::erase_if(m_nodes, [&reachable](const auto &entry) {
            return !reachable.contains(entry.first);
        });
        return true;
    }

    bool PositionGraph::setExplorerData(const PositionMoves &explorer) {
        const auto it = m_nodes.find(explorer.key);
        if (it == m_nodes.end())
            return false;

        it->second.explorer = PositionMoves(explorer);
        return true;
    }

    std::vector<PositionKey> PositionGraph::reachableWithout(const Edge *removed) const {
        // The result doubles as the breadth-first queue: everything after `next` is unvisited.
        std::vector<PositionKey> order{m_root};
        std::unordered_set<PositionKey> seen{m_root};
        for (std::size_t next = 0; next < order.size(); ++next) {
            for (const auto &edge : m_nodes.at(order[next]).edges) {
                if (&edge == removed)
                    continue;
                if (seen.insert(edge.target).second)
                    order.push_back(edge.target);
            }
        }
        return order;
    }
} // namespace csrt::domain
