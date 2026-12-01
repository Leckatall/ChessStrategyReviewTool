//
// Created by Lecka on 18/09/2025.
//

#include "app.h"

namespace csrt::application {
    App::App() : QObject(nullptr),
                 m_lichessApi(this),
                 m_repertoirePersistence(this),
                 m_explorerVM(m_lichessApi, m_repertoirePersistence),
                 m_repertoireVM(m_repertoire,this),
                 m_board(domain::Board()),
                 m_boardVM(m_board, this),
                 m_mainWindow(&m_boardVM, &m_explorerVM, &m_repertoireVM) {
        initConnections();
    }

    void App::start() {
        m_mainWindow.show();
    }

    // Temporary: these cross-feature reactions belong in the app-layer session
    // once it exists (ADR-0002); they are kept here until then.
    void App::initConnections() {
        connect(&m_boardVM, &presentation::BoardTableViewModel::boardChanged,
                &m_explorerVM, &presentation::ExplorerViewModel::setFen);
        connect(&m_boardVM, &presentation::BoardTableViewModel::boardChanged,
                &m_repertoireVM, &presentation::RepertoireViewModel::setFen);
        connect(&m_explorerVM, &presentation::ExplorerViewModel::moveClicked,
                &m_boardVM, &presentation::BoardTableViewModel::makeUciMove);
        connect(&m_repertoireVM, &presentation::RepertoireViewModel::moveClicked,
                &m_boardVM, &presentation::BoardTableViewModel::makeUciMove);
    }
}
