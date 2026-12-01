//
// Created by Lecka on 01/12/2026.
//

#ifndef CHESSREPO_MAINWINDOW_MAIN_WINDOW_H
#define CHESSREPO_MAINWINDOW_MAIN_WINDOW_H
#include <QFrame>
#include <QMainWindow>

#include "compound_widgets/chessboard_table.h"
#include "compound_widgets/explorer_table.h"
#include "compound_widgets/repertoire_manager_widget.h"
#include "viewmodels/board_table_viewmodel.h"
#include "viewmodels/explorer_viewmodel.h"
#include "viewmodels/repertoire_viewmodel.h"

namespace View {
    class MainWindow : public QMainWindow {
        Q_OBJECT

    public:
        MainWindow(Presentation::Features::Board::BoardTableViewModel *boardVM,
                   Presentation::Features::Explorer::ExplorerViewModel *explorerVM,
                   Presentation::Features::Repertoire::RepertoireViewModel *repertoireVM,
                   QWidget *parent = nullptr);

    private slots:
        void updateStatusBar();

    private:
        void initLayout();
        void initConnections();

        Presentation::Features::Repertoire::RepertoireViewModel *m_repertoireVM;
        QFrame *m_container;
        Features::Board::ChessboardTable *m_boardTable;
        Features::Explorer::ExplorerTable *m_explorerView;
        Features::Repertoire::RepertoireManagerWidget *m_repertoireManagerWidget;
    };
}

#endif //CHESSREPO_MAINWINDOW_MAIN_WINDOW_H
