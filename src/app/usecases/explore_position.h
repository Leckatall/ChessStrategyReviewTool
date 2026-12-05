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
#include "types/fen.h"
#include "types/position/position_moves.h"

namespace csrt::application {
    /**
     * Explores positions through the opening-explorer port. Only the answer to the most recent
     * request is published.
     *
     * A new request can be made before an earlier one is answered, so answers to earlier requests
     * are dropped: explored() and failed() only ever describe the last position passed to
     * explore().
     */
    class ExplorePosition : public QObject {
        Q_OBJECT

    public:
        /**
         * Creates the use case on top of @p explorer, owned by @p parent if one is given.
         *
         * @param explorer The port to ask. It must outlive this object.
         * @param parent The Qt parent, or none.
         */
        explicit ExplorePosition(OpeningExplorer &explorer, QObject *parent = nullptr);

        /**
         * Asks for the statistics of @p fen, replacing any earlier request. The answer is an
         * explored() or failed() signal, which may be emitted before this call returns.
         */
        void explore(const domain::FEN &fen);

    signals:
        /** The statistics for the latest requested position, whose FEN is @p position's. */
        void explored(const csrt::domain::PositionMoves &position);

        /** The latest request failed. @p message says why, readable by a user. */
        void failed(const QString &message);

    private:
        /** Publishes @p position if it answers the latest request; drops it otherwise. */
        void onExplored(const domain::PositionMoves &position);

        /** Publishes the failure if @p fen is the latest request; drops it otherwise. */
        void onFailed(const domain::FEN &fen, const QString &message);

        // [docs: comment-private]
        OpeningExplorer &m_explorer;
        /// The FEN of the latest request; empty until explore() is first called.
        std::optional<domain::FEN> m_latestRequest;
        // [/docs: comment-private]
    };
} // namespace csrt::application

#endif //CHESSREPO_EXPLORE_POSITION_H
