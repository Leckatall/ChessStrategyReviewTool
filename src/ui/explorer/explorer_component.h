/**
 * @file
 * The explorer component: the explorer table with the position-summary label.
 */

#ifndef CHESSREPO_EXPLORER_COMPONENT_H
#define CHESSREPO_EXPLORER_COMPONENT_H
#include <QLabel>
#include <QWidget>

#include "explorer_table_view.h"
#include "viewmodels/explorer_viewmodel.h"

namespace csrt::ui {
    /**
     * Hosts the explorer table and the position-summary label, and connects them to the explorer
     * view model.
     */
    class ExplorerComponent : public QWidget {
        Q_OBJECT

    public:
        /**
         * Creates the component for @p viewModel, owned by @p parent if one is given.
         *
         * @param viewModel The explorer view model. It must outlive this component.
         * @param parent The Qt parent, or none.
         */
        explicit ExplorerComponent(
            presentation::ExplorerViewModel *viewModel,
            QWidget *parent = nullptr);

    private slots:
        void updateSummaryLabel() const;

    private:
        void initLayout();
        void initConnections();
        presentation::ExplorerViewModel *m_viewModel;
        ExplorerTableView *m_tableView;
        QLabel *m_currentPosLabel;
    };
} // namespace csrt::ui

#endif //CHESSREPO_EXPLORER_COMPONENT_H
