/**
 * @file
 * Puts an application::SessionRepertoire into a known working-copy state for tests. Header-only;
 * a test that uses it lists repertoires.cpp and positions.cpp in its sources.
 */

#ifndef CHESSREPO_WORKING_COPIES_H
#define CHESSREPO_WORKING_COPIES_H
#include <QString>

#include "fake_repertoire_repository.h"
#include "notation/colour.h"
#include "repertoires.h"
#include "session/session_repertoire.h"

namespace csrt::test {
    /**
     * Opens a clean working copy: stores populatedRepertoire() for White in @p fake at @p path,
     * installs it in @p owner at @p path, then clears @p fake's logs.
     *
     * @param fake The repository @p owner writes through.
     * @param owner The owner to open the working copy in.
     * @param path The working copy's active path.
     */
    inline void openClean(
        FakeRepertoireRepository &fake,
        application::SessionRepertoire &owner,
        const QString &path) {
        const domain::Repertoire repertoire = populatedRepertoire(domain::Colour::White);
        fake.files[path] = application::LoadedRepertoire{repertoire, false};
        owner.install(repertoire, path);
        fake.clearLogs();
    }

    /**
     * Opens an unsaved working copy: openClean(), then a submit of changedRepertoire() for White
     * whose write to @p path fails, then clears @p fake's logs. Afterwards @p fake still holds
     * populatedRepertoire() for White at @p path, the working copy is changedRepertoire() for
     * White and unsaved, and @p path is writable again.
     *
     * @param fake The repository @p owner writes through.
     * @param owner The owner to open the working copy in.
     * @param path The working copy's active path.
     */
    inline void openUnsaved(
        FakeRepertoireRepository &fake,
        application::SessionRepertoire &owner,
        const QString &path) {
        openClean(fake, owner, path);
        fake.unwritable.insert(path);
        static_cast<void>(owner.submit(changedRepertoire(domain::Colour::White)));
        fake.unwritable.erase(path);
        fake.clearLogs();
    }
} // namespace csrt::test

#endif //CHESSREPO_WORKING_COPIES_H
