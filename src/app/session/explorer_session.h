/**
 * @file
 * The explorer session: the owner of every opening-explorer result fetched while the application
 * runs.
 */

#ifndef CHESSREPO_EXPLORER_SESSION_H
#define CHESSREPO_EXPLORER_SESSION_H
#include <optional>
#include <unordered_map>
#include <unordered_set>
#include <QObject>
#include <QString>

#include "explorer/position_moves.h"
#include "notation/position_key.h"
#include "ports/opening_explorer.h"

namespace csrt::application {
    /**
     * The latest successful opening-explorer result for each position fetched while the
     * application runs, including positions the user has left, which only the explorer session
     * changes and every change of which it announces.
     *
     * It is the only caller of the opening-explorer port and the only listener to it, so every
     * successful reply is stored, whichever request it answers and in whatever order it arrives.
     * Others read a result through result(), or ask for one with explore() or refresh() and
     * react to resultReady() or failed(). Results are kept for the object's lifetime; none is
     * evicted.
     *
     * Positions are told apart by domain::PositionKey, which ignores the move counters, so a
     * result fetched for a position serves the same position reached at another move number.
     */
    class ExplorerSession : public QObject {
        Q_OBJECT

    public:
        /**
         * Creates the session over @p explorer, owned by @p parent if one is given, with no
         * results and nothing pending.
         *
         * @param explorer The port to ask. It must outlive this object, and nothing else should
         *                 call it.
         * @param parent The Qt parent, or none.
         */
        explicit ExplorerSession(OpeningExplorer &explorer, QObject *parent = nullptr);

        /**
         * The latest successful result for @p position, or none if no request for it has
         * succeeded. A failure leaves an earlier result in place.
         *
         * Returned by value: a later reply may replace or move the stored result.
         */
        [[nodiscard]] std::optional<domain::PositionMoves> result(
            const domain::PositionKey &position) const;

        /**
         * Whether a request for @p position has been sent and no answer for it, success or
         * failure, has arrived since.
         */
        [[nodiscard]] bool isPending(const domain::PositionKey &position) const;

        /**
         * Answers with the result for @p position: if one is stored, emits resultReady() with it
         * before returning, without asking the port. Otherwise asks the port, as refresh() does,
         * unless a request for @p position is pending, whose answer will follow.
         */
        void explore(const domain::PositionKey &position);

        /**
         * Asks the port for @p position, even if it has a result or is pending. The answer is a
         * resultReady() or failed() signal, which may be emitted before this call returns. A
         * success replaces the stored result; a failure keeps it.
         */
        void refresh(const domain::PositionKey &position);

    signals:
        /**
         * A result for @p position's key is available: a successful reply was just stored,
         * replacing any earlier one, or explore() was called for a position with a stored
         * result. result() for the key already returns it.
         */
        void resultReady(const csrt::domain::PositionMoves &position);

        /**
         * A request for @p position failed. Any result stored for it is kept.
         *
         * @param position The position whose request failed.
         * @param message What went wrong, readable by a user.
         */
        void failed(const csrt::domain::PositionKey &position, const QString &message);

    private:
        /**
         * Stores @p position as the result for its key, replacing any earlier one, clears the key
         * from the pending set and emits resultReady().
         */
        void onExplored(const domain::PositionMoves &position);

        /** Clears @p position from the pending set, keeps any stored result and emits failed(). */
        void onFailed(const domain::PositionKey &position, const QString &message);

        // [docs: comment-private]
        OpeningExplorer &m_explorer;
        /// The latest successful result for each key, kept for the object's lifetime.
        std::unordered_map<domain::PositionKey, domain::PositionMoves> m_results;
        /// Keys asked for whose answer hasn't arrived. explore() doesn't ask for them again.
        std::unordered_set<domain::PositionKey> m_pending;
        // [/docs: comment-private]
    };
} // namespace csrt::application

#endif //CHESSREPO_EXPLORER_SESSION_H
