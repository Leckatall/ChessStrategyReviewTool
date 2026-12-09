/**
 * @file
 * The port through which the app layer asks for move statistics of a position.
 */

#ifndef CHESSREPO_OPENING_EXPLORER_H
#define CHESSREPO_OPENING_EXPLORER_H
#include <QObject>
#include <QString>

#include "explorer/position_moves.h"
#include "notation/position_key.h"

namespace csrt::application {
    /**
     * Driven port: move statistics for a position. The data layer implements it, and the app
     * layer knows only this interface.
     *
     * Requests are asynchronous: explore() asks, and the explored() or failed() signal answers.
     * Several requests may be in flight at once, and their answers may arrive in any order; each
     * answer names the position it is for.
     *
     * Every call asks anew: an implementation doesn't answer from results it kept, so a repeated
     * call for a position is a refresh. Keeping results is the caller's job.
     */
    class OpeningExplorer : public QObject {
        Q_OBJECT

    public:
        /** Creates the port, owned by @p parent if one is given. */
        explicit OpeningExplorer(QObject *parent = nullptr)
            : QObject(parent) {}

        /**
         * Asks for the statistics of @p position. The answer is an explored() or failed() signal
         * for that position, which may be emitted before this call returns.
         */
        virtual void explore(const domain::PositionKey &position) = 0;

    signals:
        /** Answers a request with @p position's statistics and the moves played from it. */
        void explored(const csrt::domain::PositionMoves &position);

        // [docs: comment-params]
        /**
         * Answers the request for @p position with an error instead of statistics.
         *
         * @param position The position whose request failed.
         * @param message What went wrong, readable by a user (for example a network error).
         */
        void failed(const csrt::domain::PositionKey &position, const QString &message);
        // [/docs: comment-params]
    };
} // namespace csrt::application

#endif //CHESSREPO_OPENING_EXPLORER_H
