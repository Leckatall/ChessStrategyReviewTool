/**
 * @file
 * The dialogs the main window asks for file paths and decisions: an interface tests can replace,
 * and its implementation on Qt's standard dialogs.
 */

#ifndef CHESSREPO_FILE_DIALOGS_H
#define CHESSREPO_FILE_DIALOGS_H
#include <QString>

class QWidget;

namespace csrt::ui {
    /**
     * Asks the user for the paths and decisions the File menu's commands need, and shows their
     * errors. Every method is modal: it returns once the user has answered.
     */
    class FileDialogs {
    public:
        /** Destroys the dialogs. */
        virtual ~FileDialogs() = default;

        /**
         * Asks where to create a new repertoire.
         *
         * @param parent The window the dialog belongs to, or none.
         * @returns the chosen path, or an empty string if the user cancelled.
         */
        virtual QString chooseNewPath(QWidget *parent) = 0;

        /**
         * Asks which repertoire file to open.
         *
         * @param parent The window the dialog belongs to, or none.
         * @returns the chosen path, or an empty string if the user cancelled.
         */
        virtual QString chooseOpenPath(QWidget *parent) = 0;

        /**
         * Asks where to write a copy of the open repertoire.
         *
         * @param parent The window the dialog belongs to, or none.
         * @returns the chosen path, or an empty string if the user cancelled.
         */
        virtual QString chooseSaveAsPath(QWidget *parent) = 0;

        /**
         * Asks whether to discard the unsaved changes to the open repertoire.
         *
         * @param parent The window the question belongs to, or none.
         * @returns `true` if the user chose to discard them, `false` if not.
         */
        virtual bool confirmDiscard(QWidget *parent) = 0;

        /**
         * Shows @p message as an error and waits for the user to dismiss it.
         *
         * @param parent The window the error belongs to, or none.
         * @param message The error, naming the file and the cause.
         */
        virtual void showError(QWidget *parent, const QString &message) = 0;
    };

    /**
     * FileDialogs on Qt's standard dialogs: a QFileDialog for each path, and a QMessageBox for
     * the discard question and for errors, each shown with `exec()`.
     *
     * New and Save As ask with a save dialog filtered to `Repertoires (*.csrt)`, adding the
     * `csrt` suffix to a name typed without one. Open asks with an open dialog that also offers
     * `All files (*)`, because the reader decides by a file's contents.
     */
    class QtFileDialogs : public FileDialogs {
    public:
        /** Shows a save dialog for a `.csrt` file. */
        QString chooseNewPath(QWidget *parent) override;

        /** Shows an open dialog for an existing file. */
        QString chooseOpenPath(QWidget *parent) override;

        /** Shows a save dialog for a `.csrt` file. */
        QString chooseSaveAsPath(QWidget *parent) override;

        /** Shows a warning with Discard and Cancel buttons, Cancel the default. */
        bool confirmDiscard(QWidget *parent) override;

        /** Shows a critical message box with @p message as plain text, never as markup. */
        void showError(QWidget *parent, const QString &message) override;
    };
} // namespace csrt::ui

#endif //CHESSREPO_FILE_DIALOGS_H
