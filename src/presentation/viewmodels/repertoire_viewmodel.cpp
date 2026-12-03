//
// Created by Lecka on 21/09/2025.
//

#include "repertoire_viewmodel.h"

#include <iostream>

namespace csrt::presentation {
    // DEPRECATED: uses Session directly; presentation must reach app only through use cases (ADR-0005).
    RepertoireViewModel::RepertoireViewModel(domain::RepertoireData &repertoire, application::Session &session,
                                             QObject *parent)
        : QObject(parent),
          m_repertoire(repertoire),
          m_session(session) {
        connect(&m_session, &application::Session::positionChanged,
                this, &RepertoireViewModel::refreshMoveList);
        refreshMoveList();
    }

    // DEPRECATED: changes the open repertoire through a reference instead of through an owner that announces it (ADR-0003).
    void RepertoireViewModel::setRepertoire(
        const domain::RepertoireData &repertoire) {
        m_repertoire = repertoire;
        refreshMoveList();
        emit repertoireChanged();
    }

    // DEPRECATED: changes the open repertoire through a reference instead of through an owner that announces it (ADR-0003).
    // DEPRECATED: uses Session directly; presentation must reach app only through use cases (ADR-0005).
    bool RepertoireViewModel::addNextMove(const domain::MoveData &move) {
        if (m_repertoire.data.addMoveFromNode(m_session.board().fen(), move.uci, move.stats)) {
            // The session announces the new position, which refreshes the move list.
            m_session.playMove(move.uci);
            return true;
        }
        return false;
    }

    // DEPRECATED: changes the open repertoire through a reference instead of through an owner that announces it (ADR-0003).
    // DEPRECATED: uses Session directly; presentation must reach app only through use cases (ADR-0005).
    bool RepertoireViewModel::removeMove(const domain::MoveData &move) {
        const auto current_node = m_repertoire.data.getNode(m_session.board().fen());
        const int starting_edge_count = current_node->edgeCount();
        if (current_node->findMove(move.uci)) {
            std::erase_if(current_node->edges,
                          [&](const domain::MoveEdge &e) { return e.uci == move.uci; });
        }
        const int post_edge_count = current_node->edgeCount();
        if (starting_edge_count == post_edge_count) return false;
        if (starting_edge_count - 1 == post_edge_count) {
            refreshMoveList();
            return true;
        }
        std::cout << "RepertoireViewModel::removeMove was supposed to remove 1 move - " << starting_edge_count -
                post_edge_count << " Moves removed";
        return false;
    }

    // DEPRECATED: uses Session directly; presentation must reach app only through use cases (ADR-0005).
    void RepertoireViewModel::refreshMoveList() {
        const domain::FEN fen = m_session.board().fen();
        QList<domain::MoveData> move_data_list{};
        const domain::PositionNode *node = m_repertoire.data.getNode({fen});
        if (!node) return;
        move_data_list.reserve(node->edgeCount());
        for (const auto &move_edge: node->edges) {
            domain::MoveData move_data{};
            move_data.uci = move_edge.uci;
            move_data.stats = m_repertoire.data.getNode(move_edge.target)->stats;
            move_data_list.append(move_data);
        }
        emit moveListChanged(move_data_list);
    }
}
