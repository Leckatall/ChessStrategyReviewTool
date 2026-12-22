/**
 * @file
 * The answer a use case gives when a command would discard unsaved work.
 */

#ifndef CHESSREPO_CONFIRMATION_H
#define CHESSREPO_CONFIRMATION_H

#include "session/session_repertoire.h"

namespace csrt::application {
    /**
     * A command was not carried out because it would discard unsaved changes to the working
     * copy. Calling the command again with revision as its confirmed revision allows it to
     * discard the working copy at that revision, and only at that revision: if the copy has
     * changed and is still unsaved, the command asks again. What the repeated command then does,
     * and whether it succeeds, is reported by its own result.
     */
    struct NeedsConfirmation {
        Revision revision; ///< The working copy's revision when the command was refused.
    };
} // namespace csrt::application

#endif //CHESSREPO_CONFIRMATION_H
