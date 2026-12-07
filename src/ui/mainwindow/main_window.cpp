//
// Created by Lecka on 01/12/2026.
//

#include "main_window.h"

#include <QGridLayout>

#include "menu_bar.h"

namespace csrt::ui {
    MainWindow::MainWindow(
        presentation::BoardViewModel *boardVM,
        presentation::ExplorerViewModel *explorerVM,
        QWidget *parent)
        : QMainWindow(parent),
          m_container(new QFrame(this)),
          m_boardComponent(new BoardComponent(boardVM, m_container)),
          m_explorerComponent(new ExplorerComponent(explorerVM, m_container)) {
        setWindowTitle(tr("Chess Strategy Review Tool"));
        setGeometry(0, 0, 1200, 800);
        setCentralWidget(m_container);
        setMenuBar(new WindowMenuBar(this));
        initLayout();
    }

    void MainWindow::initLayout() {
        const auto layout = new QGridLayout(m_container);
        m_boardComponent
            ->setSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::MinimumExpanding);
        layout->addWidget(m_boardComponent, 0, 0);
        m_explorerComponent
            ->setSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::MinimumExpanding);
        layout->addWidget(m_explorerComponent, 0, 1);
        layout->setColumnStretch(0, 2);
        layout->setColumnStretch(1, 1);
    }
} // namespace csrt::ui
