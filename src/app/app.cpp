//
// Created by Lecka on 18/09/2025.
//

#include "app.h"

namespace Application {
    App::App() : QObject(nullptr),
                 m_lichessApi(this),
                 m_repertoirePersistence(this),
                 m_explorerVM(m_lichessApi, m_repertoirePersistence),
                 m_repertoireVM(m_repertoire,this),
                 m_board(Domain::Features::Chess::Board()),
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
        connect(&m_boardVM, &Presentation::Features::Board::BoardTableViewModel::boardChanged,
                &m_explorerVM, &Presentation::Features::Explorer::ExplorerViewModel::setFen);
        connect(&m_boardVM, &Presentation::Features::Board::BoardTableViewModel::boardChanged,
                &m_repertoireVM, &Presentation::Features::Repertoire::RepertoireViewModel::setFen);
        connect(&m_explorerVM, &Presentation::Features::Explorer::ExplorerViewModel::moveClicked,
                &m_boardVM, &Presentation::Features::Board::BoardTableViewModel::makeUciMove);
        connect(&m_repertoireVM, &Presentation::Features::Repertoire::RepertoireViewModel::moveClicked,
                &m_boardVM, &Presentation::Features::Board::BoardTableViewModel::makeUciMove);
    }
}
