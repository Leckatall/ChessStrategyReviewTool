/**
 * @file
 * The view model behind the chessboard: what it shows and what clicking it does.
 */

#ifndef CHESSREPO_BOARD_VIEWMODEL_H
#define CHESSREPO_BOARD_VIEWMODEL_H
#include <optional>
#include <unordered_set>
#include <vector>
#include <QObject>

#include "chess/arrow.h"
#include "chess/piece.h"
#include "chess/primitives.h"
#include "usecases/play_on_board.h"

namespace csrt::presentation {
    /**
     * The pieces, selection, move targets and arrows the board shows, and the handling of the
     * user's clicks and drawn arrows.
     *
     * The position and arrows belong to the session, reached through PlayOnBoard. The selected
     * square and its targets are screen state, held here.
     */
    class BoardViewModel : public QObject {
        Q_OBJECT

    public:
        /**
         * Creates the view model on top of @p playOnBoard, owned by @p parent if one is given.
         *
         * @param playOnBoard The use case to read and play through. It must outlive this object.
         * @param parent The Qt parent, or none.
         */
        explicit BoardViewModel(application::PlayOnBoard &playOnBoard, QObject *parent = nullptr);

        /** Every piece on the board, with the square it stands on. */
        [[nodiscard]] std::vector<domain::PieceData> pieces() const;

        /** The square whose piece is selected, if any. */
        [[nodiscard]] std::optional<domain::Square> selectedSquare() const {
            return m_selectedSquare;
        }

        /** The squares the selected piece can move to; none when nothing is selected. */
        [[nodiscard]] const std::unordered_set<domain::Square> &targetSquares() const {
            return m_targetSquares;
        }

        /** The arrows drawn on the current position. */
        [[nodiscard]] const std::vector<domain::Arrow> &arrows() const;

    public slots:
        /**
         * Handles a click on @p square: plays the selected piece's move to it if it is a target,
         * otherwise selects or deselects a piece.
         */
        void handleSquareClicked(const csrt::domain::Square &square);

        /** Draws an arrow from @p from to @p to. */
        void handleArrowDrawn(const csrt::domain::Square &from, const csrt::domain::Square &to);

        /** Takes back the last move. */
        void undoMove();

    signals:
        /** Something the board shows has changed: read it all again. */
        void changed();

    private:
        /** Selects the piece on @p square if it can move; true if it was selected. */
        bool trySelect(const domain::Square &square);
        void clearSelection();
        void onPositionChanged();

        application::PlayOnBoard &m_playOnBoard;
        std::optional<domain::Square> m_selectedSquare;
        std::unordered_set<domain::Square> m_targetSquares;
    };
} // namespace csrt::presentation

#endif //CHESSREPO_BOARD_VIEWMODEL_H
