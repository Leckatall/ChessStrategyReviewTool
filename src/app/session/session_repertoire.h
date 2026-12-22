/**
 * @file
 * The session repertoire: the owner of the open repertoire's working copy and its save state.
 */

#ifndef CHESSREPO_SESSION_REPERTOIRE_H
#define CHESSREPO_SESSION_REPERTOIRE_H
#include <expected>
#include <optional>
#include <QObject>
#include <QString>
#include <QtTypes>

#include "ports/repertoire_repository.h"
#include "repertoire/repertoire.h"

namespace csrt::application {
    /**
     * Identifies one state of a SessionRepertoire. A new owner is at revision 0, and every
     * SessionRepertoire::changed() comes with a different revision.
     */
    using Revision = quint64;

    /**
     * The working copy: the open repertoire held in memory, with its active path, its unsaved
     * flag and its revision, which only this object changes. It announces every operation that
     * changes them, with a new revision, even when the values end up as they were.
     *
     * The active path is the file the working copy was last opened from or successfully written
     * to. The unsaved flag follows writes, not contents: installing a repertoire and every
     * successful write of the working copy clear it, and a failed write of a changed candidate
     * sets it. Writes go through the RepertoireRepository port before the change is announced,
     * so a listener to changed() reads the final state.
     */
    class SessionRepertoire : public QObject {
        Q_OBJECT

    public:
        /**
         * Creates an owner with no working copy, at revision 0, writing through @p repository.
         *
         * @param repository The port to write through. It must outlive this object.
         * @param parent The Qt parent, or none.
         */
        explicit SessionRepertoire(RepertoireRepository &repository, QObject *parent = nullptr);

        /** Whether a working copy is open. */
        [[nodiscard]] bool isOpen() const { return m_repertoire.has_value(); }

        /** The working copy, or none while no repertoire is open. */
        [[nodiscard]] const std::optional<domain::Repertoire> &repertoire() const {
            return m_repertoire;
        }

        /** The active path, or an empty string while no repertoire is open. */
        [[nodiscard]] const QString &activePath() const { return m_activePath; }

        /** Whether the working copy holds changes whose write failed. False while closed. */
        [[nodiscard]] bool isUnsaved() const { return m_unsaved; }

        /** The current revision: 0 for a new owner, different after every changed(). */
        [[nodiscard]] Revision revision() const { return m_revision; }

        /**
         * Makes @p repertoire the working copy with @p path as its active path, not unsaved,
         * replacing any open working copy without writing anything, and emits changed().
         *
         * @param repertoire The repertoire to hold, as loaded from or written to @p path.
         * @param path The file @p repertoire was read from or written to.
         */
        void install(const domain::Repertoire &repertoire, const QString &path);

        /**
         * Releases the working copy and emits changed(). Does nothing, and emits nothing, while
         * no repertoire is open.
         */
        void close();

        /**
         * Offers @p candidate as the new working copy. Only call it while a repertoire is open.
         *
         * A candidate equal to the working copy changes nothing and emits nothing. Otherwise the
         * candidate is written to the active path, then becomes the working copy, unsaved if the
         * write failed, and changed() is emitted once.
         *
         * @returns nothing if the candidate was equal or its write succeeded, otherwise the
         *          write's error. The candidate is the working copy either way.
         */
        std::expected<void, RepertoireError> submit(const domain::Repertoire &candidate);

        /**
         * Writes @p repertoire to @p path, then installs it as install() does.
         *
         * @returns nothing on success. On failure, the write's error, with the working copy, its
         *          path, its flag and its revision unchanged and nothing emitted.
         */
        std::expected<void, RepertoireError> create(
            const domain::Repertoire &repertoire,
            const QString &path);

        /**
         * Writes the complete working copy to @p path, then makes @p path the active path, clears
         * the unsaved flag and emits changed(). Only call it while a repertoire is open.
         *
         * @returns nothing on success. On failure, the write's error, with the working copy, its
         *          path, its flag and its revision unchanged and nothing emitted.
         */
        std::expected<void, RepertoireError> saveAs(const QString &path);

    signals:
        /**
         * An operation on the working copy has completed and revision() has a new value: install(),
         * close() of an open copy, submit() of a changed candidate, or a successful create() or
         * saveAs(). The working copy, active path and unsaved flag may hold the same values as
         * before, as after a successful saveAs() of a clean copy to its active path. Read the
         * final state from this object.
         */
        void changed();

    private:
        RepertoireRepository &m_repository;
        /// The working copy; none while no repertoire is open.
        std::optional<domain::Repertoire> m_repertoire;
        /// The active path; empty while no repertoire is open.
        QString m_activePath;
        /// Whether the last write of a changed candidate failed and none has succeeded since.
        bool m_unsaved = false;
        /// Changes on every changed().
        Revision m_revision = 0;
    };
} // namespace csrt::application

#endif //CHESSREPO_SESSION_REPERTOIRE_H
