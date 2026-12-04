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

namespace csrt::ui {
    class MainWindow : public QMainWindow
    {
        Q_OBJECT

    public:
        MainWindow(
            presentation::BoardTableViewModel *boardVM,
            presentation::ExplorerViewModel *explorerVM,
            presentation::RepertoireViewModel *repertoireVM,
            QWidget *parent = nullptr);

    private slots:
        void updateStatusBar();

    private:
        void initLayout();
        void initConnections();

        presentation::RepertoireViewModel *m_repertoireVM;
        QFrame *m_container;
        ChessboardTable *m_boardTable;
        ExplorerTable *m_explorerView;
        RepertoireManagerWidget *m_repertoireManagerWidget;
    };
} // namespace csrt::ui

#endif //CHESSREPO_MAINWINDOW_MAIN_WINDOW_H
