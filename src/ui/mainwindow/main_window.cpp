//
// Created by Lecka on 01/12/2026.
//

#include "main_window.h"

#include <QAction>
#include <QCloseEvent>
#include <QGridLayout>
#include <QMenu>
#include <QMenuBar>

namespace csrt::ui {
    MainWindow::MainWindow(
        presentation::BoardViewModel *boardVM,
        presentation::ExplorerViewModel *explorerVM,
        presentation::RepertoireFileViewModel *fileVM,
        FileDialogs &dialogs,
        QWidget *parent)
        : QMainWindow(parent),
          m_fileVM(fileVM),
          m_dialogs(dialogs),
          m_container(new QFrame(this)),
          m_boardComponent(new BoardComponent(boardVM, m_container)),
          m_explorerComponent(new ExplorerComponent(explorerVM, m_container)) {
        setGeometry(0, 0, 1200, 800);
        setCentralWidget(m_container);
        initMenu();
        initLayout();
        connect(
            m_fileVM,
            &presentation::RepertoireFileViewModel::stateChanged,
            this,
            &MainWindow::showFileState);
        connect(
            m_fileVM,
            &presentation::RepertoireFileViewModel::repertoireOpened,
            m_boardComponent,
            &BoardComponent::showFromSide);
        showFileState();
    }

    void MainWindow::initMenu() {
        QMenu *fileMenu = menuBar()->addMenu(tr("&File"));
        QMenu *newMenu = fileMenu->addMenu(tr("&New"));
        QAction *newWhite = newMenu->addAction(tr("White"));
        newWhite->setObjectName(QStringLiteral("newWhiteAction"));
        connect(newWhite, &QAction::triggered, this, [this] {
            newRepertoire(domain::Colour::White);
        });
        QAction *newBlack = newMenu->addAction(tr("Black"));
        newBlack->setObjectName(QStringLiteral("newBlackAction"));
        connect(newBlack, &QAction::triggered, this, [this] {
            newRepertoire(domain::Colour::Black);
        });
        QAction *open = fileMenu->addAction(tr("&Open..."));
        open->setObjectName(QStringLiteral("openAction"));
        connect(open, &QAction::triggered, this, &MainWindow::openRepertoire);
        m_saveAsAction = fileMenu->addAction(tr("Save &As..."));
        m_saveAsAction->setObjectName(QStringLiteral("saveAsAction"));
        connect(m_saveAsAction, &QAction::triggered, this, &MainWindow::saveRepertoireAs);
        m_closeAction = fileMenu->addAction(tr("&Close"));
        m_closeAction->setObjectName(QStringLiteral("closeAction"));
        connect(m_closeAction, &QAction::triggered, this, &MainWindow::closeRepertoire);
        fileMenu->addSeparator();
        QAction *exit = fileMenu->addAction(tr("E&xit"));
        exit->setObjectName(QStringLiteral("exitAction"));
        connect(exit, &QAction::triggered, this, &QWidget::close);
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

    void MainWindow::newRepertoire(const domain::Colour colour) {
        const QString path = m_dialogs.chooseNewPath(this);
        if (path.isEmpty()) {
            return;
        }
        settle(m_fileVM->newRepertoire(colour, path));
    }

    void MainWindow::openRepertoire() {
        const QString path = m_dialogs.chooseOpenPath(this);
        if (path.isEmpty()) {
            return;
        }
        settle(m_fileVM->open(path));
    }

    void MainWindow::saveRepertoireAs() {
        const QString path = m_dialogs.chooseSaveAsPath(this);
        if (path.isEmpty()) {
            return;
        }
        settle(m_fileVM->saveAs(path));
    }

    void MainWindow::closeRepertoire() {
        settle(m_fileVM->close());
    }

    presentation::CommandOutcome MainWindow::settle(presentation::CommandOutcome outcome) {
        using Kind = presentation::CommandOutcome::Kind;
        while (outcome.kind == Kind::NeedsConfirmation) {
            if (!m_dialogs.confirmDiscard(this)) {
                m_fileVM->cancelPending();
                return outcome;
            }
            outcome = m_fileVM->confirmPending();
        }
        if (outcome.kind == Kind::Failed) {
            m_dialogs.showError(this, outcome.message);
        }
        return outcome;
    }

    void MainWindow::closeEvent(QCloseEvent *event) {
        if (settle(m_fileVM->quit()).kind == presentation::CommandOutcome::Kind::Done) {
            event->accept();
        } else {
            event->ignore();
        }
    }

    void MainWindow::showFileState() {
        setWindowTitle(m_fileVM->windowTitle());
        setWindowModified(m_fileVM->isModified());
        m_saveAsAction->setEnabled(m_fileVM->canSaveAs());
        m_closeAction->setEnabled(m_fileVM->canClose());
    }
} // namespace csrt::ui
