//
// Created by Lecka on 02/12/2026.
//

#include "composition_root.h"

#include "types/collections.h"

namespace csrt::root {
    void registerMetatypes() {
        qRegisterMetaType<domain::FEN>("FEN");
        qRegisterMetaType<domain::UCIMove>("UCIMove");
        qRegisterMetaType<domain::PositionStats>("csrt::domain::PositionStats");
        qRegisterMetaType<domain::PositionKey>("csrt::domain::PositionKey");
        qRegisterMetaType<domain::PositionGraph>("csrt::domain::PositionGraph");
        qRegisterMetaType<domain::MoveData>("csrt::domain::MoveData");
    }

    CompositionRoot::CompositionRoot()
        : m_explorePosition(m_lichessApi),
          m_playOnBoard(m_session),
          m_explorerVM(m_explorePosition, m_repertoirePersistence, m_session),
          m_repertoireVM(m_repertoire, m_session),
          m_boardVM(m_playOnBoard),
          m_mainWindow(&m_boardVM, &m_explorerVM, &m_repertoireVM) {}
} // namespace csrt::root
