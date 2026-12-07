/**
 * @file
 * The opening explorer's table view and its settings.
 */

#include "explorer_table_view.h"

#include <QHeaderView>

#include "explorer/explorer_table_model.h"
#include "winrate_delegate.h"

namespace csrt::ui {
    ExplorerTableView::ExplorerTableView(QWidget *parent)
        : QTableView(parent) {
        setShowGrid(false);
        setFrameStyle(Box);
        setLineWidth(1);

        verticalHeader()->setVisible(false);
        // Header-wide settings, because a model reset drops any set for one section. The move and
        // popularity columns fit their contents, the win rates (the last column) take the rest of
        // the width, and none can be dragged wider than the view.
        horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
        horizontalHeader()->setStretchLastSection(true);
        static_assert(
            presentation::ExplorerTableModel::Winrates ==
                presentation::ExplorerTableModel::ColumnCount - 1,
            "the win rates must be the last column to stretch");
        horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
        verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);

        setSelectionMode(SingleSelection);
        setSelectionBehavior(SelectRows);
        setEditTriggers(NoEditTriggers);
        setItemDelegateForColumn(
            presentation::ExplorerTableModel::Winrates,
            new WinrateDelegate(this));
    }
} // namespace csrt::ui
