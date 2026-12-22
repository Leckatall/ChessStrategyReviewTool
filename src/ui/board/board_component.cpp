/**
 * @file
 * The board component's layout and connections.
 */

#include "board_component.h"

#include <QGridLayout>

#include "common/layouts/square_layout.h"

namespace csrt::ui {
    BoardComponent::BoardComponent(presentation::BoardViewModel *viewModel, QWidget *parent)
        : QWidget(parent),
          m_viewModel(viewModel),
          m_flipBtn(new QPushButton("Flip", this)),
          m_undoBtn(new QPushButton("Undo", this)),
          m_moveHistoryLbl(new QLabel("MoveHistoryLabel", this)),
          m_boardGraphicsView(new BoardGraphicsView(viewModel, this)) {
        initLayout();
        initConnections();
    }

    void BoardComponent::setHistoryLabel(const QString &pgnStr) const {
        m_moveHistoryLbl->setText(pgnStr);
    }

    void BoardComponent::showFromSide(const domain::Colour colour) {
        m_boardGraphicsView->setFlipped(colour == domain::Colour::Black);
    }

    void BoardComponent::initLayout() {
        // ReSharper disable once CppDFAMemoryLeak
        const auto layout = new QGridLayout(this);
        m_boardGraphicsView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        m_moveHistoryLbl->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        m_flipBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        m_undoBtn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        // Keeps the board view square, leaving the rest of its cell to the component.
        const auto boardLayout = new SquareLayout();
        layout->addLayout(boardLayout, 0, 0, 1, 2);
        boardLayout->addWidget(m_boardGraphicsView);
        layout->addWidget(m_flipBtn, 1, 0);
        layout->addWidget(m_undoBtn, 1, 1);
        layout->addWidget(m_moveHistoryLbl, 2, 0, 1, 2);
        layout->setRowStretch(0, 5); // board: Tall
        layout->setRowStretch(1, 0); // buttons: Short
        layout->setRowStretch(2, 1); // move history: Medium

        layout->setColumnStretch(0, 1);
        layout->setColumnStretch(1, 1);
        layout->setColumnStretch(2, 1);
        setLayout(layout);
    }

    void BoardComponent::initConnections() {
        connect(
            m_boardGraphicsView,
            &BoardGraphicsView::squareClicked,
            m_viewModel,
            &presentation::BoardViewModel::handleSquareClicked);
        connect(
            m_boardGraphicsView,
            &BoardGraphicsView::arrowDrawn,
            m_viewModel,
            &presentation::BoardViewModel::handleArrowDrawn);
        connect(m_flipBtn, &QPushButton::clicked, m_boardGraphicsView, &BoardGraphicsView::flip);
        connect(
            m_undoBtn,
            &QPushButton::clicked,
            m_viewModel,
            &presentation::BoardViewModel::undoMove);
    }
} // namespace csrt::ui
