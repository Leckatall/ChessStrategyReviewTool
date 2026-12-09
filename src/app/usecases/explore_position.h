/**
 * @file
 * The use case that fetches move statistics for the position the user is looking at.
 */

#ifndef CHESSREPO_EXPLORE_POSITION_H
#define CHESSREPO_EXPLORE_POSITION_H
#include <optional>
#include <QObject>
#include <QString>

#include "explorer/position_moves.h"
#include "notation/position_key.h"
#include "notation/uci_move.h"
#include "session/explorer_session.h"
#include "session/session.h"

namespace csrt::application {
    /**
     * Explores the session's current position through the explorer session, and plays the moves
     * chosen from its statistics.
     *
     * It follows the session: when it is built, and for each new position the session announces,
     * it asks the explorer session for that position's result. The explorer session answers at
     * once from a stored result, waits for a request already pending, or asks the port. An
     * explicit call to explore() always asks the port.
     *
     * The use case holds no results: ExplorerSession keeps every one. Results can arrive out of
     * order and for positions the session has left; explored() and failed() pass on only those
     * for the session's current position, read when each arrives. currentResult() reads the
     * stored result for that position.
     */
    class ExplorePosition : public QObject {
        Q_OBJECT

    public:
        /**
         * Creates the use case on top of @p session and @p explorer, owned by @p parent if one is
         * given, and follows the session's current position as it does on a position change.
         *
         * @param session The session whose position is explored. It must outlive this object.
         * @param explorer The owner of the explorer results, through which the use case asks for
         *                 statistics. It must outlive this object.
         * @param parent The Qt parent, or none.
         */
        ExplorePosition(Session &session, ExplorerSession &explorer, QObject *parent = nullptr);

        /**
         * Asks again for the statistics of the session's current position, even if a result is
         * stored or a request is pending, as a refresh. The answer is an explored() or failed()
         * signal, which may be emitted before this call returns.
         */
        void explore();

        /**
         * The stored result for the session's current position, or none if no request for it
         * has succeeded.
         *
         * Returned by value: the explorer session may replace the stored result.
         */
        [[nodiscard]] std::optional<domain::PositionMoves> currentResult() const;

        /**
         * Plays @p move on the session, which then announces the new position.
         *
         * @returns false, without playing anything, if @p move is not legal in the current
         *          position, such as a move from the statistics of an earlier position.
         */
        bool playMove(const domain::UCIMove &move);

    signals:
        /** The statistics for the session's current position, whose key is @p position's. */
        void explored(const csrt::domain::PositionMoves &position);

        /**
         * A request for the session's current position failed. @p message says why, readable by
         * a user.
         *
         * Nothing connects to it yet: no view shows explorer errors.
         */
        void failed(const QString &message);

    private:
        /** The key of the session's current position. */
        [[nodiscard]] domain::PositionKey currentPosition() const;

        /**
         * Asks the explorer session for the current position's result, which onResultReady()
         * publishes, before this call returns if a result is stored.
         */
        void onPositionChanged();

        /** Publishes @p position if it is for the current position; drops it otherwise. */
        void onResultReady(const domain::PositionMoves &position);

        /** Publishes the failure if @p position is the current position; drops it otherwise. */
        void onFailed(const domain::PositionKey &position, const QString &message);

        Session &m_session;
        ExplorerSession &m_explorer;
    };
} // namespace csrt::application

#endif //CHESSREPO_EXPLORE_POSITION_H
