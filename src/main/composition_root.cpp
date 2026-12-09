//
// Created by Lecka on 02/12/2026.
//

#include "composition_root.h"

namespace csrt::root {
    CompositionRoot::CompositionRoot()
        : m_explorerSession(m_lichessApi),
          m_explorePosition(m_session, m_explorerSession),
          m_playOnBoard(m_session),
          m_explorerVM(m_explorePosition),
          m_boardVM(m_playOnBoard),
          m_mainWindow(&m_boardVM, &m_explorerVM) {}
} // namespace csrt::root
