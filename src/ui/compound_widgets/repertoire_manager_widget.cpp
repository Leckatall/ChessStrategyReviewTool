//
// Created by Lecka on 22/09/2025.
//

#include "repertoire_manager_widget.h"

namespace csrt::ui {
    RepertoireManagerWidget::RepertoireManagerWidget(
        presentation::RepertoireViewModel *viewModel,
        QWidget *parent)
        : QWidget(parent),
          m_viewModel(viewModel),
          m_deck(new MovesDeck(this)),
          m_addLineBtn(new QPushButton("Add Line", this)) {
        initLayout();
        initConnections();
    }

    void RepertoireManagerWidget::initLayout() {
        // ReSharper disable once CppDFAMemoryLeak
        const auto layout = new QVBoxLayout(this);
        layout->addWidget(m_deck);
        layout->addWidget(m_addLineBtn);
        setLayout(layout);
    }

    void RepertoireManagerWidget::initConnections() {
        connect(
            m_viewModel,
            &presentation::RepertoireViewModel::moveListChanged,
            m_deck,
            &MovesDeck::setMoves);
        connect(
            m_deck,
            &MovesDeck::moveClicked,
            m_viewModel,
            &presentation::RepertoireViewModel::addNextMove);
        connect(m_addLineBtn, &QPushButton::clicked, this, [this] { emit addLineRequested(); });
    }
} // namespace csrt::ui
