/**
 * @file
 * The main window: the board and explorer side by side under the File menu.
 */

#ifndef CHESSREPO_MAINWINDOW_MAIN_WINDOW_H
#define CHESSREPO_MAINWINDOW_MAIN_WINDOW_H
#include <QAction>
#include <QFrame>
#include <QMainWindow>

#include "board/board_component.h"
#include "board/board_vm.h"
#include "explorer/explorer_component.h"
#include "explorer/explorer_vm.h"
#include "file_dialogs.h"
#include "notation/colour.h"
#include "repertoire/repertoire_file_vm.h"

namespace csrt::ui {
    /**
     * The application's window: the board component beside the explorer component, under a File
     * menu whose commands run through the repertoire file view model.
     */
    class MainWindow : public QMainWindow {
        Q_OBJECT

    public:
        /**
         * Creates the window on its view models.
         *
         * @param boardVM The board view model. It must outlive this window.
         * @param explorerVM The explorer view model. It must outlive this window.
         * @param fileVM The view model behind the File menu and the title. It must outlive this
         *        window.
         * @param dialogs The dialogs the File menu's commands ask. They must outlive this window.
         * @param parent The Qt parent, or none.
         */
        MainWindow(
            presentation::BoardViewModel *boardVM,
            presentation::ExplorerViewModel *explorerVM,
            presentation::RepertoireFileViewModel *fileVM,
            FileDialogs &dialogs,
            QWidget *parent = nullptr);

    protected:
        /**
         * Closes the window only if the app may quit: with unsaved changes, only after the user
         * confirms discarding them.
         */
        void closeEvent(QCloseEvent *event) override;

    private:
        /** Builds the File menu: the New submenu, Open, Save As, Close and Exit. */
        void initMenu();
        void initLayout();
        /**
         * Shows the file view model's state: the title and modified marker, and which of Save As
         * and Close are enabled.
         */
        void showFileState();
        /** File > New: asks for a path, then creates an empty repertoire for @p colour there. */
        void newRepertoire(domain::Colour colour);
        /** File > Open: asks for a path, then opens the repertoire there. */
        void openRepertoire();
        /** File > Save As: asks for a path, then writes the open repertoire there. */
        void saveRepertoireAs();
        /** File > Close: closes the open repertoire. */
        void closeRepertoire();
        /**
         * Ends a file command that returned @p outcome. While it needs confirmation, asks
         * whether to discard the unsaved changes: on yes, repeats it with the view model's
         * confirmPending(), which may ask again; on no, cancels it. Shows a failure's message.
         *
         * @param outcome What the command returned.
         * @returns how the command finally ended: NeedsConfirmation if the user declined.
         */
        presentation::CommandOutcome settle(presentation::CommandOutcome outcome);

        /// The File menu's commands and the window title follow it.
        presentation::RepertoireFileViewModel *m_fileVM;
        /// Asked for paths and decisions by the File menu's commands.
        FileDialogs &m_dialogs;
        /// File > Save As; owned by the File menu.
        QAction *m_saveAsAction = nullptr;
        /// File > Close; owned by the File menu.
        QAction *m_closeAction = nullptr;
        QFrame *m_container;
        BoardComponent *m_boardComponent;
        ExplorerComponent *m_explorerComponent;
    };
} // namespace csrt::ui

#endif //CHESSREPO_MAINWINDOW_MAIN_WINDOW_H
