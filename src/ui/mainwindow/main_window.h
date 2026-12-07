//
// Created by Lecka on 01/12/2026.
//

#ifndef CHESSREPO_MAINWINDOW_MAIN_WINDOW_H
#define CHESSREPO_MAINWINDOW_MAIN_WINDOW_H
#include <QFrame>
#include <QMainWindow>

#include "board/board_component.h"
#include "board/board_vm.h"
#include "explorer/explorer_component.h"
#include "explorer/explorer_vm.h"

namespace csrt::ui {
    class MainWindow : public QMainWindow {
        Q_OBJECT

    public:
        MainWindow(
            presentation::BoardViewModel *boardVM,
            presentation::ExplorerViewModel *explorerVM,
            QWidget *parent = nullptr);

    private:
        void initLayout();

        QFrame *m_container;
        BoardComponent *m_boardComponent;
        ExplorerComponent *m_explorerComponent;
    };
} // namespace csrt::ui

#endif //CHESSREPO_MAINWINDOW_MAIN_WINDOW_H
