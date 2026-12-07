//
// Created by Lecka on 01/12/2026.
//

#include "main_window.h"

#include <QGridLayout>
#include <QStatusBar>

#include "menu_bar.h"

namespace csrt::ui {
    MainWindow::MainWindow(
        presentation::BoardViewModel *boardVM,
        presentation::ExplorerViewModel *explorerVM,
        presentation::RepertoireViewModel *repertoireVM,
        QWidget *parent)
        : QMainWindow(parent),
          m_repertoireVM(repertoireVM),
          m_container(new QFrame(this)),
          m_boardComponent(new BoardComponent(boardVM, m_container)),
          m_explorerComponent(new ExplorerComponent(explorerVM, m_container)),
          m_repertoireManagerWidget(new RepertoireManagerWidget(repertoireVM, m_container)) {
        setWindowTitle(tr("Chess Strategy Review Tool"));
        setGeometry(0, 0, 1200, 800);
        setCentralWidget(m_container);
        setMenuBar(new WindowMenuBar(this));
        initLayout();
        initConnections();
        updateStatusBar();
    }

    void MainWindow::initLayout() {
        const auto layout = new QGridLayout(m_container);
        m_boardComponent
            ->setSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::MinimumExpanding);
        layout->addWidget(m_boardComponent, 0, 0, 2, 1);
        m_repertoireManagerWidget
            ->setSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::MinimumExpanding);
        layout->addWidget(m_repertoireManagerWidget, 0, 1);
        m_explorerComponent
            ->setSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::MinimumExpanding);
        layout->addWidget(m_explorerComponent, 1, 1);
        layout->setColumnStretch(0, 2);
        layout->setColumnStretch(1, 1);
    }

    void MainWindow::initConnections() {
        connect(
            m_repertoireVM,
            &presentation::RepertoireViewModel::repertoireChanged,
            this,
            &MainWindow::updateStatusBar);
    }

    void MainWindow::updateStatusBar() {
        statusBar()->showMessage(tr("Loaded Repertoire: ") + m_repertoireVM->repertoireName());
    }
} // namespace csrt::ui
