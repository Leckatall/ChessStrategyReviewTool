//
// Created by Lecka on 21/09/2025.
//

#include "repertoire_viewmodel.h"

#include <iostream>

namespace csrt::presentation {
    // DEPRECATED: uses Session directly; presentation must reach app only through use cases
    // (ADR-0005).
    RepertoireViewModel::RepertoireViewModel(
        domain::RepertoireData &repertoire,
        application::Session &session,
        QObject *parent)
        : QObject(parent),
          m_repertoire(repertoire),
          m_session(session) {
        connect(
            &m_session,
            &application::Session::positionChanged,
            this,
            &RepertoireViewModel::refreshMoveList);
        refreshMoveList();
    }

    // DEPRECATED: changes the open repertoire through a reference instead of through an owner
    // that announces it (ADR-0003).
    void RepertoireViewModel::setRepertoire(const domain::RepertoireData &repertoire) {
        m_repertoire = repertoire;
        refreshMoveList();
        emit repertoireChanged();
    }

    // DEPRECATED: changes the open repertoire through a reference instead of through an owner
    // that announces it (ADR-0003).
    // DEPRECATED: uses Session directly; presentation must reach app only through use cases
    // (ADR-0005).
    bool RepertoireViewModel::addNextMove(const domain::MoveData &move) {
        if (m_repertoire.data.addMoveFromNode(m_session.board().fen(), move.uci, move.stats)) {
            // The session announces the new position, which refreshes the move list.
            m_session.playMove(move.uci);
            return true;
        }
        return false;
    }

    // DEPRECATED: changes the open repertoire through a reference instead of through an owner
    // that announces it (ADR-0003).
    // DEPRECATED: uses Session directly; presentation must reach app only through use cases
    // (ADR-0005).
    bool RepertoireViewModel::removeMove(const domain::MoveData &move) {
        const auto currentNode = m_repertoire.data.node(m_session.board().fen());
        const int startingEdgeCount = currentNode->edgeCount();
        if (currentNode->findMove(move.uci)) {
            std::erase_if(currentNode->edges, [&](const domain::MoveEdge &e) {
                return e.uci == move.uci;
            });
        }
        const int postEdgeCount = currentNode->edgeCount();
        if (startingEdgeCount == postEdgeCount)
            return false;
        if (startingEdgeCount - 1 == postEdgeCount) {
            refreshMoveList();
            return true;
        }
        std::cout << "RepertoireViewModel::removeMove was supposed to remove 1 move - "
                  << startingEdgeCount - postEdgeCount << " Moves removed";
        return false;
    }

    // DEPRECATED: uses Session directly; presentation must reach app only through use cases
    // (ADR-0005).
    void RepertoireViewModel::refreshMoveList() {
        const domain::FEN fen = m_session.board().fen();
        QList<domain::MoveData> moveDataList{};
        const domain::PositionNode *node = m_repertoire.data.node({fen});
        if (!node)
            return;
        moveDataList.reserve(node->edgeCount());
        for (const auto &moveEdge : node->edges) {
            domain::MoveData moveData{};
            moveData.uci = moveEdge.uci;
            moveData.stats = m_repertoire.data.node(moveEdge.target)->stats;
            moveDataList.append(moveData);
        }
        emit moveListChanged(moveDataList);
    }
} // namespace csrt::presentation
