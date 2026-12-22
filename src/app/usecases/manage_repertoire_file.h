/**
 * @file
 * The use case through which repertoire files are created, opened, saved under a new path and
 * closed.
 */

#ifndef CHESSREPO_MANAGE_REPERTOIRE_FILE_H
#define CHESSREPO_MANAGE_REPERTOIRE_FILE_H
#include <optional>
#include <variant>
#include <QObject>
#include <QString>

#include "confirmation.h"
#include "notation/colour.h"
#include "ports/repertoire_repository.h"
#include "session/session.h"
#include "session/session_repertoire.h"

namespace csrt::application {
    /** A file command was carried out. */
    struct FileDone {};

    /** A file command failed and changed nothing, except as its command says. */
    struct FileFailure {
        /** Why the command failed. */
        enum class Kind {
            Unreadable,         ///< The file could not be opened or read.
            NotARepertoire,     ///< The file isn't JSON, or isn't a repertoire document.
            UnsupportedVersion, ///< The file's major version is not one this app reads.
            Invalid,            ///< A repertoire document whose contents can't be read.
            Unwritable,         ///< The file could not be written; the old file is unchanged.
            NewerFormat ///< The file was written by a newer minor version, so it is not opened.
        };

        Kind kind;    ///< What went wrong.
        QString path; ///< The file the command read or wrote.
        /// The cause, readable by a user, as RepertoireError::detail gives it. Empty for
        /// Kind::NewerFormat.
        QString detail;
    };

    /**
     * What a file command did: carried out, refused until the discard of unsaved changes is
     * confirmed, or failed.
     */
    using FileResult = std::variant<FileDone, NeedsConfirmation, FileFailure>;

    /**
     * Creates, opens, saves under a new path and closes repertoire files, and decides whether
     * the app may quit.
     *
     * It coordinates the SessionRepertoire, which owns the working copy, the Session, whose
     * navigation starts afresh after New and Open, and the RepertoireRepository port, through
     * which Open reads. It changes neither owner's state itself.
     *
     * The discard guard: while the working copy is unsaved, New, Open, close() and quit() return
     * NeedsConfirmation with the current revision and change nothing, unless they are given that
     * same revision as confirmed. Open reads the file and refuses an ineligible one before it
     * asks.
     */
    class ManageRepertoireFile : public QObject {
        Q_OBJECT

    public:
        /**
         * Creates the use case on top of @p owner, @p session and @p repository.
         *
         * @param owner The owner of the working copy. It must outlive this object.
         * @param session The session whose navigation New and Open start afresh. It must outlive
         *                this object.
         * @param repository The port Open reads through. It must outlive this object.
         * @param parent The Qt parent, or none.
         */
        ManageRepertoireFile(
            SessionRepertoire &owner,
            Session &session,
            RepertoireRepository &repository,
            QObject *parent = nullptr);

        /** Whether a repertoire is open. */
        [[nodiscard]] bool isOpen() const;

        /** The open repertoire's active path, or an empty string while none is open. */
        [[nodiscard]] QString activePath() const;

        /** Whether the working copy holds changes whose write failed. False while closed. */
        [[nodiscard]] bool isUnsaved() const;

        /** The open repertoire's colour, or none while no repertoire is open. */
        [[nodiscard]] std::optional<domain::Colour> colour() const;

        /**
         * Writes an empty repertoire for @p colour to @p path and opens it, then starts a fresh
         * navigation and emits repertoireOpened(). Guarded.
         *
         * @param colour The side the new repertoire is for.
         * @param path The file to create.
         * @param confirmed The revision whose unsaved changes the caller agreed to discard.
         * @returns FileDone, NeedsConfirmation, or a FileFailure of kind
         *          FileFailure::Kind::Unwritable, with nothing changed.
         */
        FileResult newRepertoire(
            domain::Colour colour,
            const QString &path,
            std::optional<Revision> confirmed = std::nullopt);

        /**
         * Reads the repertoire at @p path and opens it, then starts a fresh navigation and emits
         * repertoireOpened(). A file that can't be read, or was written by a newer minor version
         * of the format, is refused before the discard guard asks.
         *
         * @param path The file to open.
         * @param confirmed The revision whose unsaved changes the caller agreed to discard.
         * @returns FileDone, NeedsConfirmation, or a FileFailure with nothing changed.
         */
        FileResult open(const QString &path, std::optional<Revision> confirmed = std::nullopt);

        /**
         * Writes the complete working copy to @p path and makes it the active path. The board is
         * left as it is. Only call it while a repertoire is open.
         *
         * @param path The file to write.
         * @returns FileDone, or a FileFailure of kind FileFailure::Kind::Unwritable with nothing
         *          changed.
         */
        FileResult saveAs(const QString &path);

        /**
         * Releases the working copy. The board is left as it is. Guarded.
         *
         * @param confirmed The revision whose unsaved changes the caller agreed to discard.
         * @returns FileDone or NeedsConfirmation.
         */
        FileResult close(std::optional<Revision> confirmed = std::nullopt);

        /**
         * Decides whether the app may quit, changing nothing. Guarded.
         *
         * @param confirmed The revision whose unsaved changes the caller agreed to discard.
         * @returns FileDone if the app may quit, or NeedsConfirmation.
         */
        FileResult quit(std::optional<Revision> confirmed = std::nullopt);

    signals:
        /**
         * The working copy, its active path, its unsaved flag or its open state may have
         * changed: relays SessionRepertoire::changed(). Read the new state from this object.
         */
        void stateChanged();

        /**
         * New or Open has completed: the repertoire for @p colour is open and the fresh
         * navigation has been announced.
         *
         * @param colour The opened repertoire's colour.
         */
        void repertoireOpened(csrt::domain::Colour colour);

    private:
        /**
         * The discard guard: whether a guarded command must ask before it goes on.
         *
         * @param confirmed The revision whose unsaved changes the caller agreed to discard.
         * @returns NeedsConfirmation with the current revision while the working copy is unsaved
         *          and @p confirmed is not that revision; otherwise none, and the command may go
         *          on.
         */
        [[nodiscard]] std::optional<NeedsConfirmation> discardGuard(
            std::optional<Revision> confirmed) const;

        SessionRepertoire &m_owner;
        Session &m_session;
        RepertoireRepository &m_repository;
    };
} // namespace csrt::application

#endif //CHESSREPO_MANAGE_REPERTOIRE_FILE_H
