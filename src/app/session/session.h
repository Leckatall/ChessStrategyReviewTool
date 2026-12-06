/**
 * @file
 * The session: the owner of the current board position and the arrows drawn on it.
 */

#ifndef CHESSREPO_SESSION_H
#define CHESSREPO_SESSION_H
#include <vector>
#include <QObject>

#include "chess/arrow.h"
#include "chess/board.h"
#include "types/uci_move.h"

namespace csrt::application {
    /**
     * The current board position and the arrows drawn on it, which only the session changes and
     * every change of which it announces.
     *
     * Others read the position through board() and call playMove() or undoMove() to change it,
     * then react to positionChanged(), instead of keeping a board of their own. Arrows belong to
     * the position they were drawn on: they are read through arrows(), added with addArrow(), and
     * cleared whenever the position changes.
     */
    class Session : public QObject {
        Q_OBJECT

    public:
        /** Creates a session at the starting position, owned by @p parent if one is given. */
        explicit Session(QObject *parent = nullptr);

        /** The current position. The reference stays valid for the session's lifetime. */
        [[nodiscard]] const domain::Board &board() const { return m_board; }

        // [docs: comment-returns]
        /**
         * Plays @p move on the board and emits positionChanged().
         *
         * The move is not checked for legality. Any arrows are cleared before positionChanged()
         * is emitted, and arrowsChanged() follows it if there were any.
         *
         * @returns false, without emitting positionChanged(), if playing the move leaves the
         *          position unchanged.
         */
        bool playMove(const domain::UCIMove &move);
        // [/docs: comment-returns]

        /**
         * Takes back the last move played with playMove() and emits positionChanged().
         *
         * Arrows are cleared as they are by playMove().
         *
         * @returns false, without emitting positionChanged(), if no move has been played or the
         *          position doesn't change.
         */
        bool undoMove();

        /** The arrows drawn on the current position, in the order they were added. */
        [[nodiscard]] const std::vector<domain::Arrow> &arrows() const { return m_arrows; }

        /**
         * Adds @p arrow to the current position and emits arrowsChanged().
         *
         * @returns false, without emitting arrowsChanged(), if an equal arrow is already there.
         */
        bool addArrow(const domain::Arrow &arrow);

    signals:
        /** The position has changed: a move was played or taken back. Read it from board(). */
        void positionChanged();

        /** The arrows have changed: one was added or they were cleared. Read them from arrows(). */
        void arrowsChanged();

    private:
        /** Announces a new position, clearing the arrows first. */
        void announceNewPosition();

        domain::Board m_board;
        std::vector<domain::Arrow> m_arrows;
    };
} // namespace csrt::application

#endif //CHESSREPO_SESSION_H
