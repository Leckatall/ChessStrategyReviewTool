/**
 * @file
 * The use case that fetches move statistics for the position the user is looking at.
 */

#ifndef CHESSREPO_EXPLORE_POSITION_H
#define CHESSREPO_EXPLORE_POSITION_H
#include <optional>
#include <QObject>
#include <QString>

#include "ports/opening_explorer.h"
#include "session/session.h"
#include "types/fen.h"
#include "types/position/position_moves.h"
#include "types/uci_move.h"

namespace csrt::application {
    /**
     * Explores the session's current position through the opening-explorer port, and plays the
     * moves chosen from its statistics.
     *
     * It follows the session: it asks for the position the session starts in when it is built,
     * and for each new position the session announces. A position change that leaves the FEN it
     * last asked for is not asked for again; explore() always asks.
     *
     * A new request can be made before an earlier one is answered, so answers to earlier requests
     * are dropped: explored() and failed() only ever describe the latest request. The latest
     * published result stays readable through latestResult().
     */
    class ExplorePosition : public QObject {
        Q_OBJECT

    public:
        /**
         * Creates the use case on top of @p session and @p explorer, owned by @p parent if one is
         * given, and asks for the session's current position.
         *
         * @param session The session whose position is explored. It must outlive this object.
         * @param explorer The port to ask. It must outlive this object.
         * @param parent The Qt parent, or none.
         */
        ExplorePosition(Session &session, OpeningExplorer &explorer, QObject *parent = nullptr);

        /**
         * Asks for the statistics of the session's current position, replacing any earlier
         * request, even if that position was asked for already. The answer is an explored() or
         * failed() signal, which may be emitted before this call returns.
         */
        void explore();

        /**
         * The latest result explored() published; empty until the first one.
         *
         * It describes the latest request answered, which may not be the current position while
         * a newer request is waiting for its answer.
         */
        [[nodiscard]] const std::optional<domain::PositionMoves> &latestResult() const {
            return m_latestResult;
        }

        /**
         * Plays @p move on the session, which then announces the new position.
         *
         * @returns false, without playing anything, if @p move is not legal in the current
         *          position, such as a move from the statistics of an earlier position.
         */
        bool playMove(const domain::UCIMove &move);

    signals:
        /** The statistics for the latest requested position, whose FEN is @p position's. */
        void explored(const csrt::domain::PositionMoves &position);

        /**
         * The latest request failed. @p message says why, readable by a user.
         *
         * Nothing connects to it yet: no view shows explorer errors.
         */
        void failed(const QString &message);

    private:
        /** Asks for the new position, unless it is the position last asked for. */
        void onPositionChanged();

        /** Publishes @p position if it answers the latest request; drops it otherwise. */
        void onExplored(const domain::PositionMoves &position);

        /** Publishes the failure if @p fen is the latest request; drops it otherwise. */
        void onFailed(const domain::FEN &fen, const QString &message);

        Session &m_session;
        // [docs: comment-private]
        OpeningExplorer &m_explorer;
        /// The FEN of the latest request; empty until explore() is first called.
        std::optional<domain::FEN> m_latestRequest;
        // [/docs: comment-private]
        /// The latest published result, returned by latestResult().
        std::optional<domain::PositionMoves> m_latestResult;
    };
} // namespace csrt::application

#endif //CHESSREPO_EXPLORE_POSITION_H
