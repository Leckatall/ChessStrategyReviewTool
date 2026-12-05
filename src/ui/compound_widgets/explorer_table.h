//
// Created by Lecka on 22/09/2025.
//

#ifndef CHESSREPO_EXPLORER_TABLE_H
#define CHESSREPO_EXPLORER_TABLE_H
#include <QLabel>
#include <QWidget>
#include <qtmetamacros.h>

#include "components/explorer/explorer_tblview.h"
#include "types/uci_move.h"
#include "viewmodels/explorer_viewmodel.h"

namespace csrt::ui {
    class ExplorerTable : public QWidget {
        Q_OBJECT

    public:
        explicit ExplorerTable(
            presentation::ExplorerViewModel *viewModel,
            QWidget *parent = nullptr);

    signals:
        void moveIndexClicked(QModelIndex uciMove);

    public slots:
        void updatePositionStatsLabel() const;

    private:
        void initLayout();
        void initConnections();
        presentation::ExplorerViewModel *m_viewModel;
        ExplorerTblView *m_tblView;
        QLabel *m_currentPosLabel;
    };
} // namespace csrt::ui

#endif //CHESSREPO_EXPLORER_TABLE_H
