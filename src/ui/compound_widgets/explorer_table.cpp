//
// Created by Lecka on 22/09/2025.
//

#include "explorer_table.h"

#include <qboxlayout.h>

namespace csrt::ui {
    ExplorerTable::ExplorerTable(presentation::ExplorerViewModel *viewModel, QWidget *parent)
        : QWidget(parent),
          m_viewModel(viewModel),
          m_tblView(new ExplorerTblView(this)),
          m_currentPosLabel(new QLabel(this)) {
        m_tblView->setModel(m_viewModel->tableModel());
        m_tblView->initUI();
        initLayout();
        initConnections();
    }

    void ExplorerTable::updatePositionStatsLabel() const {
        m_currentPosLabel->setText(m_viewModel->positionSummary());
    }

    void ExplorerTable::initLayout() {
        // ReSharper disable once CppDFAMemoryLeak
        const auto layout = new QVBoxLayout(this);
        m_tblView->setSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::MinimumExpanding);
        layout->addWidget(m_tblView);
        m_currentPosLabel->setSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::Minimum);
        layout->addWidget(m_currentPosLabel);
        setLayout(layout);
    }

    void ExplorerTable::initConnections() {
        connect(m_tblView, &ExplorerTblView::clicked, this, [this](const QModelIndex &index) {
            emit moveIndexClicked(index);
        });
        connect(
            m_viewModel,
            &presentation::ExplorerViewModel::positionSummaryChanged,
            this,
            &ExplorerTable::updatePositionStatsLabel);
    }
} // namespace csrt::ui
