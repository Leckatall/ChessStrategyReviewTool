/**
 * @file
 * The board component: the board view with its Flip and Undo buttons and move history.
 */

#ifndef CHESSREPO_BOARD_COMPONENT_H
#define CHESSREPO_BOARD_COMPONENT_H
#include <QLabel>
#include <QPushButton>
#include <QWidget>

#include "board/board_vm.h"
#include "board_graphics_view.h"
#include "notation/colour.h"

namespace csrt::ui {
    /**
     * Hosts the board view, the Flip and Undo buttons and the move-history label, and connects
     * them to the board view model.
     */
    class BoardComponent : public QWidget {
        Q_OBJECT

    public:
        /**
         * Creates the component for @p viewModel, owned by @p parent if one is given.
         *
         * @param viewModel The board view model. It must outlive this component.
         * @param parent The Qt parent, or none.
         */
        explicit BoardComponent(presentation::BoardViewModel *viewModel, QWidget *parent = nullptr);

    public slots:
        /** Shows @p pgnStr as the move history. */
        void setHistoryLabel(const QString &pgnStr) const;

        /** Turns the board so that @p colour's side is at the bottom, whatever it showed before. */
        void showFromSide(csrt::domain::Colour colour);

    private:
        void initLayout();

        void initConnections();

        presentation::BoardViewModel *m_viewModel;
        QPushButton *m_flipBtn;
        QPushButton *m_undoBtn;
        QLabel *m_moveHistoryLbl;
        BoardGraphicsView *m_boardGraphicsView;
    };
} // namespace csrt::ui

#endif //CHESSREPO_BOARD_COMPONENT_H
