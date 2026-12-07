/**
 * @file
 * The opening explorer's table view.
 */

#ifndef CHESSREPO_EXPLORER_TABLE_VIEW_H
#define CHESSREPO_EXPLORER_TABLE_VIEW_H
#include <QTableView>

namespace csrt::ui {
    /**
     * Shows the explorer table model: one row per move, selected a whole row at a time and never
     * edited, with the win-rate column drawn by a WinrateDelegate. Its host sets the model.
     */
    class ExplorerTableView : public QTableView {
        Q_OBJECT

    public:
        /**
         * Creates and sets up the view, with no model.
         *
         * @param parent The Qt parent, or none.
         */
        explicit ExplorerTableView(QWidget *parent = nullptr);
    };
} // namespace csrt::ui

#endif //CHESSREPO_EXPLORER_TABLE_VIEW_H
