//
// Created by Lecka on 22/09/2025.
//

#ifndef CHESSREPO_CHESSBOARD_TABLE_H
#define CHESSREPO_CHESSBOARD_TABLE_H
#include <QLabel>
#include <QPushButton>
#include <QWidget>
#include <qtmetamacros.h>

#include "components/chessboard/board_tblview.h"
#include "viewmodels/board_table_viewmodel.h"

namespace csrt::ui {
    class ChessboardTable : public QWidget
    {
        Q_OBJECT

    public:
        explicit ChessboardTable(
            presentation::BoardTableViewModel *viewModel,
            QWidget *parent = nullptr);

    public slots:
        void setHistoryLabel(const QString &pgnStr) const;

    private:
        void initLayout();

        void initConnections();

        presentation::BoardTableViewModel *m_viewModel;
        QPushButton *m_flipBtn;
        QPushButton *m_undoBtn;
        QLabel *m_moveHistoryLbl;
        BoardTblView *m_tblView;
    };
} // namespace csrt::ui

#endif //CHESSREPO_CHESSBOARD_TABLE_H
