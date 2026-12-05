/**
 * @file
 * The session: the owner of the current board position.
 */

#ifndef CHESSREPO_SESSION_H
#define CHESSREPO_SESSION_H
#include <QObject>

#include "chess/board.h"
#include "types/uci_move.h"

namespace csrt::application {
    /**
     * The current board position, which only the session changes and every change of which it
     * announces.
     *
     * Others read the position through board() and call playMove() or undoMove() to change it,
     * then react to positionChanged(), instead of keeping a board of their own.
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
         * The move is not checked for legality.
         *
         * @returns false, without emitting positionChanged(), if playing the move leaves the
         *          position unchanged.
         */
        bool playMove(const domain::UCIMove &move);
        // [/docs: comment-returns]

        /**
         * Takes back the last move played with playMove() and emits positionChanged().
         *
         * @returns false, without emitting positionChanged(), if no move has been played or the
         *          position doesn't change.
         */
        bool undoMove();

    signals:
        /** The position has changed: a move was played or taken back. Read it from board(). */
        void positionChanged();

    private:
        domain::Board m_board;
    };
} // namespace csrt::application

#endif //CHESSREPO_SESSION_H
