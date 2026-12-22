/**
 * @file
 * The view model behind the File menu and the window title: what they show and what their
 * commands do.
 */

#ifndef CHESSREPO_REPERTOIRE_FILE_VM_H
#define CHESSREPO_REPERTOIRE_FILE_VM_H
#include <functional>
#include <optional>
#include <QObject>
#include <QString>

#include "notation/colour.h"
#include "session/session_repertoire.h"
#include "usecases/manage_repertoire_file.h"

namespace csrt::presentation {
    /** What a file command did, with the text to show the user when it failed. */
    struct CommandOutcome {
        /** How the command ended. */
        enum class Kind {
            Done,              ///< The command was carried out, or there was nothing to do.
            NeedsConfirmation, ///< It would discard unsaved changes: ask, then confirm or cancel.
            Failed             ///< It failed and changed nothing; show message.
        };

        Kind kind;       ///< How the command ended.
        QString message; ///< For Kind::Failed, the error naming the path and cause; else empty.
    };

    /**
     * The window title, the modified marker and which file commands are available, and the File
     * menu's commands: New, Open, Save As, Close and quitting.
     *
     * A command that would discard unsaved changes returns CommandOutcome::Kind::NeedsConfirmation
     * and is held as pending: confirmPending() repeats it, allowed to discard the changes it was
     * refused for, and cancelPending() drops it. The working copy belongs to the session
     * repertoire, reached through ManageRepertoireFile.
     */
    class RepertoireFileViewModel : public QObject {
        Q_OBJECT

    public:
        /**
         * Creates the view model on top of @p files.
         *
         * @param files The use case to read and command through. It must outlive this object.
         * @param parent The Qt parent, or none.
         */
        explicit RepertoireFileViewModel(
            application::ManageRepertoireFile &files,
            QObject *parent = nullptr);

        /**
         * The window title: `<file name>[*] — Chess Strategy Review Tool` while a repertoire is
         * open, with `[*]` as Qt's placeholder for the modified marker, otherwise
         * `Chess Strategy Review Tool`.
         */
        [[nodiscard]] QString windowTitle() const;

        /** Whether the window shows the modified marker: the working copy is unsaved. */
        [[nodiscard]] bool isModified() const;

        /** Whether Save As is available: a repertoire is open. */
        [[nodiscard]] bool canSaveAs() const;

        /** Whether Close is available: a repertoire is open. */
        [[nodiscard]] bool canClose() const;

        /**
         * Creates an empty repertoire for @p colour at @p path and opens it.
         *
         * @param colour The side the new repertoire is for.
         * @param path The file to create.
         * @returns how the command ended.
         */
        CommandOutcome newRepertoire(domain::Colour colour, const QString &path);

        /**
         * Opens the repertoire at @p path.
         *
         * @param path The file to open.
         * @returns how the command ended.
         */
        CommandOutcome open(const QString &path);

        /**
         * Writes the working copy to @p path and makes it the active file. Only call it while
         * canSaveAs() is true.
         *
         * @param path The file to write.
         * @returns how the command ended.
         */
        CommandOutcome saveAs(const QString &path);

        /**
         * Closes the open repertoire.
         *
         * @returns how the command ended.
         */
        CommandOutcome close();

        /**
         * Asks whether the app may quit.
         *
         * @returns CommandOutcome::Kind::Done if it may, or
         *          CommandOutcome::Kind::NeedsConfirmation.
         */
        CommandOutcome quit();

        /**
         * Repeats the pending command, allowed to discard the unsaved changes it was refused
         * for. If the working copy has changed since, the command may ask again and stays
         * pending; otherwise it is no longer pending. With nothing pending, does nothing.
         *
         * @returns how the repeated command ended, or CommandOutcome::Kind::Done with nothing
         *          pending.
         */
        CommandOutcome confirmPending();

        /** Drops the pending command, if any, without running it. */
        void cancelPending();

    signals:
        /** The title, the modified flag or the commands' availability may have changed. */
        void stateChanged();

        /**
         * New or Open has completed and the repertoire for @p colour is open.
         *
         * @param colour The opened repertoire's colour.
         */
        void repertoireOpened(csrt::domain::Colour colour);

    private:
        /**
         * A use-case command with its arguments bound, taking the revision whose unsaved
         * changes it may discard.
         */
        using Command =
            std::function<application::FileResult(std::optional<application::Revision>)>;

        /**
         * A command refused for unsaved changes, waiting for confirmPending() or cancelPending().
         */
        struct PendingCommand {
            Command command;                ///< The refused command, with its arguments.
            application::Revision revision; ///< The revision it was refused at.
        };

        /**
         * Runs @p command with @p confirmed, holds it as pending if it needs confirmation and
         * drops any pending command otherwise.
         *
         * @param command The command to run.
         * @param confirmed The revision whose unsaved changes it may discard, or none.
         * @returns the command's outcome.
         */
        CommandOutcome run(Command command, std::optional<application::Revision> confirmed);

        /**
         * Turns a use-case result into an outcome, with the display text for a failure.
         *
         * @param result What the use-case command returned.
         * @returns the matching outcome.
         */
        [[nodiscard]] static CommandOutcome outcomeOf(const application::FileResult &result);

        application::ManageRepertoireFile &m_files;
        /// The command that last needed confirmation, until it is confirmed, cancelled or
        /// replaced.
        std::optional<PendingCommand> m_pending;
    };
} // namespace csrt::presentation

#endif //CHESSREPO_REPERTOIRE_FILE_VM_H
