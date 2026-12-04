//
// Created by Lecka on 22/09/2025.
//

#include "chessboard_table.h"

#include <QGridLayout>

#include "viewmodels/board_table_viewmodel.h"

namespace csrt::ui {
    ChessboardTable::ChessboardTable(presentation::BoardTableViewModel *viewModel, QWidget *parent)
        : QWidget(parent),
          m_viewModel(viewModel),
          m_flipBtn(new QPushButton("Flip", this)),
          m_undoBtn(new QPushButton("Undo", this)),
          m_moveHistoryLbl(new QLabel("MoveHistoryLabel", this)),
          m_tblView(new BoardTblView(this)) {
        m_tblView->setModel(m_viewModel->boardProxyModel());
        initLayout();
        initConnections();
    }

    void ChessboardTable::setHistoryLabel(const QString &pgnStr) const {
        m_moveHistoryLbl->setText(pgnStr);
    }

    void ChessboardTable::initLayout() {
        // ReSharper disable once CppDFAMemoryLeak
        const auto layout = new QGridLayout(this);
        m_tblView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        m_moveHistoryLbl->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        m_flipBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        m_undoBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        layout->addWidget(m_tblView, 0, 0, 1, 2);
        layout->addWidget(m_flipBtn, 1, 0);
        layout->addWidget(m_undoBtn, 1, 1);
        layout->addWidget(m_moveHistoryLbl, 2, 0, 1, 2);
        layout->setRowStretch(0, 5); // tblView: Tall
        layout->setRowStretch(1, 0); // buttons: Short
        layout->setRowStretch(2, 1); // move history: Medium

        layout->setColumnStretch(0, 1);
        layout->setColumnStretch(1, 1);
        layout->setColumnStretch(2, 1);
        setLayout(layout);
    }

    void ChessboardTable::initConnections() {
        connect(
            m_flipBtn,
            &QPushButton::clicked,
            m_viewModel,
            &presentation::BoardTableViewModel::flipBoard);
        connect(
            m_undoBtn,
            &QPushButton::clicked,
            m_viewModel,
            &presentation::BoardTableViewModel::undoMove);
        connect(
            m_tblView,
            &BoardTblView::squareClicked,
            m_viewModel,
            &presentation::BoardTableViewModel::handleSquareClicked);
    }
} // namespace csrt::ui
