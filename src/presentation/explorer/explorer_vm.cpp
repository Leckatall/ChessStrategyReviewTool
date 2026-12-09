//
// Created by Lecka on 18/09/2025.
//

#include "explorer_vm.h"

namespace csrt::presentation {
    ExplorerViewModel::ExplorerViewModel(
        application::ExplorePosition &explorePosition,
        QObject *parent)
        : QObject(parent),
          m_explorePosition(explorePosition),
          m_tableModel(this) {
        initConnections();
        // The current position's result may have been stored before this view model existed.
        if (const auto current = m_explorePosition.currentResult()) {
            onExplored(*current);
        }
    }

    void ExplorerViewModel::initConnections() {
        connect(
            &m_tableModel,
            &ExplorerTableModel::moveClicked,
            this,
            [this](const domain::UCIMove &uci) { m_explorePosition.playMove(uci); });
        connect(
            &m_explorePosition,
            &application::ExplorePosition::explored,
            this,
            &ExplorerViewModel::onExplored);
    }

    void ExplorerViewModel::indexClicked(const QModelIndex &index) {
        m_tableModel.handleClick(index);
    }

    // [docs: update-explorer-table]
    void ExplorerViewModel::onExplored(const domain::PositionMoves &position) {
        m_tableModel.setPosition(position);
        updatePositionSummary(position.stats);
    }
    // [/docs: update-explorer-table]

    void ExplorerViewModel::updatePositionSummary(const domain::PositionStats &position) {
        QString text = QString("Games: %1\nWhite Wins: %2\nDraws: %3\nBlack Wins: %4")
                           .arg(position.games)
                           .arg(position.whiteWins)
                           .arg(position.draws)
                           .arg(position.blackWins);
        // if (position.opening) {
        //     text += QString("\nOpening(name: \"%1\" eco: \"%2\")")
        //             .arg(position.opening.name, position.opening.eco);
        // }
        if (m_positionSummary == text)
            return;
        m_positionSummary = text;
        emit positionSummaryChanged();
    }
} // namespace csrt::presentation
