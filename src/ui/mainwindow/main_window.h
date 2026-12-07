//
// Created by Lecka on 01/12/2026.
//

#ifndef CHESSREPO_MAINWINDOW_MAIN_WINDOW_H
#define CHESSREPO_MAINWINDOW_MAIN_WINDOW_H
#include <QFrame>
#include <QMainWindow>

#include "board/board_component.h"
#include "compound_widgets/repertoire_manager_widget.h"
#include "explorer/explorer_component.h"
#include "viewmodels/board_viewmodel.h"
#include "viewmodels/explorer_viewmodel.h"
#include "viewmodels/repertoire_viewmodel.h"

namespace csrt::ui {
    class MainWindow : public QMainWindow {
        Q_OBJECT

    public:
        MainWindow(
            presentation::BoardViewModel *boardVM,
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
        BoardComponent *m_boardComponent;
        ExplorerComponent *m_explorerComponent;
        RepertoireManagerWidget *m_repertoireManagerWidget;
    };
} // namespace csrt::ui

#endif //CHESSREPO_MAINWINDOW_MAIN_WINDOW_H
