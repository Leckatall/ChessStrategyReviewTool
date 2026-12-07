/**
 * @file
 * The explorer component's layout and connections.
 */

#include "explorer_component.h"

#include <QVBoxLayout>

namespace csrt::ui {
    ExplorerComponent::ExplorerComponent(
        presentation::ExplorerViewModel *viewModel,
        QWidget *parent)
        : QWidget(parent),
          m_viewModel(viewModel),
          m_tableView(new ExplorerTableView(this)),
          m_currentPosLabel(new QLabel(this)) {
        m_tableView->setModel(m_viewModel->tableModel());
        initLayout();
        initConnections();
        updateSummaryLabel();
    }

    void ExplorerComponent::updateSummaryLabel() const {
        m_currentPosLabel->setText(m_viewModel->positionSummary());
    }

    void ExplorerComponent::initLayout() {
        // ReSharper disable once CppDFAMemoryLeak
        const auto layout = new QVBoxLayout(this);
        m_tableView->setSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::MinimumExpanding);
        layout->addWidget(m_tableView);
        m_currentPosLabel->setSizePolicy(QSizePolicy::MinimumExpanding, QSizePolicy::Minimum);
        layout->addWidget(m_currentPosLabel);
        setLayout(layout);
    }

    void ExplorerComponent::initConnections() {
        connect(
            m_tableView,
            &ExplorerTableView::clicked,
            m_viewModel,
            &presentation::ExplorerViewModel::indexClicked);
        connect(
            m_viewModel,
            &presentation::ExplorerViewModel::positionSummaryChanged,
            this,
            &ExplorerComponent::updateSummaryLabel);
    }
} // namespace csrt::ui
