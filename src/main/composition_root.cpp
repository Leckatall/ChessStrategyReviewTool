//
// Created by Lecka on 02/12/2026.
//

#include "composition_root.h"

namespace csrt::root {
    CompositionRoot::CompositionRoot()
        : m_explorerSession(m_lichessApi),
          m_sessionRepertoire(m_repertoireFiles),
          m_explorePosition(m_session, m_explorerSession),
          m_playOnBoard(m_session),
          m_manageRepertoireFile(m_sessionRepertoire, m_session, m_repertoireFiles),
          m_explorerVM(m_explorePosition),
          m_boardVM(m_playOnBoard),
          m_repertoireFileVM(m_manageRepertoireFile),
          m_mainWindow(&m_boardVM, &m_explorerVM, &m_repertoireFileVM, m_fileDialogs) {}
} // namespace csrt::root
