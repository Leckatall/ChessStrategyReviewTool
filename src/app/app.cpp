//
// Created by Lecka on 18/09/2025.
//

#include "app.h"

namespace csrt::application {
    App::App() : QObject(nullptr),
                 m_lichessApi(this),
                 m_repertoirePersistence(this),
                 m_explorerVM(m_lichessApi, m_repertoirePersistence, m_session),
                 m_repertoireVM(m_repertoire, m_session, this),
                 m_boardVM(m_session, this),
                 m_mainWindow(&m_boardVM, &m_explorerVM, &m_repertoireVM) {
    }

    void App::start() {
        m_mainWindow.show();
    }
}
