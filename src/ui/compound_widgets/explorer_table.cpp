//
// Created by Lecka on 22/09/2025.
//

#include "explorer_table.h"

#include <qboxlayout.h>

namespace csrt::ui {
    ExplorerTable::ExplorerTable(presentation::ExplorerViewModel *view_model,
                                 QWidget *parent)
        : QWidget(parent),
          m_viewModel(view_model),
          m_tblView(new ExplorerTblView(this)),
          m_current_pos_label(new QLabel(this)) {
        m_tblView->setModel(m_viewModel->tableModel());
        m_tblView->initUI();
        initLayout();
        initConnections();
    }

    void ExplorerTable::updatePositionStatsLabel() const {
        m_current_pos_label->setText(m_viewModel->positionSummary());
    }

    void ExplorerTable::initLayout() {
        // ReSharper disable once CppDFAMemoryLeak
        const auto layout = new QVBoxLayout(this);
        m_tblView->setSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::MinimumExpanding);
        layout->addWidget(m_tblView);
        m_current_pos_label->setSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::Minimum);
        layout->addWidget(m_current_pos_label);
        setLayout(layout);
    }

    void ExplorerTable::initConnections() {
        connect(m_tblView, &ExplorerTblView::clicked,
                this, [this](const QModelIndex &index) { emit moveIndexClicked(index); });
        connect(m_viewModel, &presentation::ExplorerViewModel::positionSummaryChanged,
                this, &ExplorerTable::updatePositionStatsLabel);
    }
}
