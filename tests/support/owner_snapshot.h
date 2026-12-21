/**
 * @file
 * Snapshots of an application::SessionRepertoire's state, and a recorder that takes one on every
 * application::SessionRepertoire::changed(). Header-only; a test that uses it lists it in its
 * sources, so that its QObject is processed by moc.
 */

#ifndef CHESSREPO_OWNER_SNAPSHOT_H
#define CHESSREPO_OWNER_SNAPSHOT_H
#include <cstddef>
#include <optional>
#include <QList>
#include <QObject>
#include <QString>

#include "fake_repertoire_repository.h"
#include "repertoire/repertoire.h"
#include "session/session_repertoire.h"

namespace csrt::test {
    /**
     * What an application::SessionRepertoire and its FakeRepertoireRepository hold at one
     * moment.
     */
    struct OwnerSnapshot {
        /// application::SessionRepertoire::isOpen().
        bool open = false;
        /// The working copy, if one is open.
        std::optional<domain::Repertoire> repertoire;
        /// The active path.
        QString path;
        /// application::SessionRepertoire::isUnsaved().
        bool unsaved = false;
        /// application::SessionRepertoire::revision().
        application::Revision revision = 0;
        /// How many save() calls FakeRepertoireRepository::saves holds.
        std::size_t saves = 0;

        /** Snapshots are equal when every field is. */
        bool operator==(const OwnerSnapshot &other) const = default;
    };

    /** Returns the current state of @p owner, with the number of saves @p fake has recorded. */
    inline OwnerSnapshot snapshotOf(
        const application::SessionRepertoire &owner,
        const FakeRepertoireRepository &fake) {
        return OwnerSnapshot{
            owner.isOpen(),
            owner.repertoire(),
            owner.activePath(),
            owner.isUnsaved(),
            owner.revision(),
            fake.saves.size()};
    }

    /**
     * Records a snapshot of an application::SessionRepertoire, taken inside the handler, on every
     * application::SessionRepertoire::changed() it emits while the recorder exists.
     */
    class OwnerRecorder : public QObject {
        Q_OBJECT

    public:
        /**
         * Starts recording @p owner's changes, counting the saves in @p fake. Both must outlive
         * the recorder.
         *
         * @param owner The owner whose changed() signals are recorded.
         * @param fake The repository @p owner writes through.
         * @param parent The Qt parent, or none.
         */
        OwnerRecorder(
            const application::SessionRepertoire &owner,
            const FakeRepertoireRepository &fake,
            QObject *parent = nullptr)
            : QObject(parent) {
            connect(&owner, &application::SessionRepertoire::changed, this, [this, &owner, &fake] {
                snapshots.append(snapshotOf(owner, fake));
            });
        }

        /** Forgets the snapshots recorded so far; recording continues. */
        void clear() { snapshots.clear(); }

        /// One snapshot per changed() since the recorder was made or last cleared, oldest first.
        QList<OwnerSnapshot> snapshots;
    };
} // namespace csrt::test

#endif //CHESSREPO_OWNER_SNAPSHOT_H
