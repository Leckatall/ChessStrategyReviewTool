//
// Created by Lecka on 18/09/2025.
//

#ifndef CHESSREPO_APP_H
#define CHESSREPO_APP_H
#include <QObject>

#include "data/persistence/repertoire_persistence.h"
#include "mainwindow/main_window.h"
#include "models/explorer_tblmodel.h"
#include "viewmodels/board_table_viewmodel.h"
#include "viewmodels/explorer_viewmodel.h"
#include "viewmodels/repertoire_viewmodel.h"

namespace csrt::application {
    class App: public QObject {
        Q_OBJECT
    public:
        App();
        void start();

    private:
        void initConnections();

        data::LichessExplorerService m_lichessApi;
        data::RepertoirePersistence m_repertoirePersistence;
        domain::RepertoireData m_repertoire;

        presentation::ExplorerViewModel m_explorerVM;
        presentation::RepertoireViewModel m_repertoireVM;
        domain::Board m_board;
        presentation::BoardTableViewModel m_boardVM;

        // Declared last so it is destroyed before the view models it refers to.
        ui::MainWindow m_mainWindow;
    };
}



#endif //CHESSREPO_APP_H
