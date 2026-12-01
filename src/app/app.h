//
// Created by Lecka on 18/09/2025.
//

#ifndef CHESSREPO_APP_H
#define CHESSREPO_APP_H
#include <QObject>

#include "infrastructure/persistence/repertoire_persistence.h"
#include "mainwindow/main_window.h"
#include "models/explorer_tblmodel.h"
#include "viewmodels/board_table_viewmodel.h"
#include "viewmodels/explorer_viewmodel.h"
#include "viewmodels/repertoire_viewmodel.h"

namespace Application {
    class App: public QObject {
        Q_OBJECT
    public:
        App();
        void start();

    private:
        void initConnections();

        Infrastructure::Features::Explorer::LichessExplorerService m_lichessApi;
        Infrastructure::Features::Repertoire::RepertoirePersistence m_repertoirePersistence;
        Domain::Types::Repertoire::RepertoireData m_repertoire;

        Presentation::Features::Explorer::ExplorerViewModel m_explorerVM;
        Presentation::Features::Repertoire::RepertoireViewModel m_repertoireVM;
        Domain::Features::Chess::Board m_board;
        Presentation::Features::Board::BoardTableViewModel m_boardVM;

        // Declared last so it is destroyed before the view models it refers to.
        View::MainWindow m_mainWindow;
    };
}



#endif //CHESSREPO_APP_H
