/**
 * @file
 * The use case through which the board is shown and played on.
 */

#ifndef CHESSREPO_PLAY_ON_BOARD_H
#define CHESSREPO_PLAY_ON_BOARD_H
#include <unordered_set>
#include <vector>
#include <QObject>

#include "chess/piece.h"
#include "notation/arrow.h"
#include "notation/square.h"
#include "session/session.h"

namespace csrt::application {
    /**
     * Shows the session's position and arrows, and plays moves and draws arrows on it.
     *
     * The session stays the owner of both: this use case reads them, asks the session to change
     * them, and passes on its notifications.
     */
    class PlayOnBoard : public QObject {
        Q_OBJECT

    public:
        /**
         * Creates the use case on top of @p session, owned by @p parent if one is given.
         *
         * @param session The session that owns the position and arrows. It must outlive this
         *                object.
         * @param parent The Qt parent, or none.
         */
        explicit PlayOnBoard(Session &session, QObject *parent = nullptr);

        /** Every piece on the board, with the square it stands on. */
        [[nodiscard]] std::vector<domain::PieceData> pieces() const;

        /** The squares the piece on @p square can move to; none if it can't move. */
        [[nodiscard]] std::unordered_set<domain::Square> legalTargetsFrom(
            const domain::Square &square) const;

        /**
         * Plays the move from @p from to @p to and emits positionChanged().
         *
         * The squares are those legalTargetsFrom() gives: a king moved onto its own rook's square
         * castles, and a pawn reaching the last rank becomes a queen.
         *
         * @returns false, without emitting anything, if no legal move joins the two squares.
         */
        bool playMove(const domain::Square &from, const domain::Square &to);

        /**
         * Takes back the last move and emits positionChanged().
         *
         * @returns false, without emitting anything, if there is no move to take back.
         */
        bool undoMove();

        /** The arrows drawn on the current position, in the order they were drawn. */
        [[nodiscard]] const std::vector<domain::Arrow> &arrows() const;

        /**
         * Draws @p arrow on the current position and emits arrowsChanged().
         *
         * @returns false, without emitting anything, if the arrow starts and ends on the same
         *          square or an equal arrow is already drawn.
         */
        bool drawArrow(const domain::Arrow &arrow);

    signals:
        /** The position has changed. Arrows are already cleared when this is emitted. */
        void positionChanged();

        /** The arrows have changed. Read them from arrows(). */
        void arrowsChanged();

    private:
        Session &m_session;
    };
} // namespace csrt::application

#endif //CHESSREPO_PLAY_ON_BOARD_H
