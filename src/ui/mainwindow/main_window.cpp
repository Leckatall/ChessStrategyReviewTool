//
// Created by Lecka on 01/12/2026.
//

#include "main_window.h"

#include <QGridLayout>
#include <QStatusBar>

#include "menu_bar.h"

namespace View {
    MainWindow::MainWindow(Presentation::Features::Board::BoardTableViewModel *boardVM,
                           Presentation::Features::Explorer::ExplorerViewModel *explorerVM,
                           Presentation::Features::Repertoire::RepertoireViewModel *repertoireVM,
                           QWidget *parent)
        : QMainWindow(parent),
          m_repertoireVM(repertoireVM),
          m_container(new QFrame(this)),
          m_boardTable(new Features::Board::ChessboardTable(boardVM, m_container)),
          m_explorerView(new Features::Explorer::ExplorerTable(explorerVM, m_container)),
          m_repertoireManagerWidget(new Features::Repertoire::RepertoireManagerWidget(repertoireVM, m_container)) {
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
        m_boardTable->setSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::MinimumExpanding);
        layout->addWidget(m_boardTable, 0, 0, 2, 1);
        m_repertoireManagerWidget->setSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::MinimumExpanding);
        layout->addWidget(m_repertoireManagerWidget, 0, 1);
        m_explorerView->setSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::MinimumExpanding);
        layout->addWidget(m_explorerView, 1, 1);
        layout->setColumnStretch(0, 2);
        layout->setColumnStretch(1, 1);
    }

    void MainWindow::initConnections() {
        connect(m_repertoireVM, &Presentation::Features::Repertoire::RepertoireViewModel::repertoireChanged,
                this, &MainWindow::updateStatusBar);
    }

    void MainWindow::updateStatusBar() {
        statusBar()->showMessage(tr("Loaded Repertoire: ") + m_repertoireVM->repertoireName());
    }
}
