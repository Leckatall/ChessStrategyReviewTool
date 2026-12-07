//
// Created by Lecka on 18/09/2025.
//

#ifndef CHESSREPO_EXPLORER_VIEWMODEL_H
#define CHESSREPO_EXPLORER_VIEWMODEL_H
#include <QObject>
#include <QString>

#include "models/explorer_table_model.h"
#include "types/position/position_moves.h"
#include "usecases/explore_position.h"

namespace csrt::presentation {
    class ExplorerViewModel : public QObject {
        Q_OBJECT

        Q_PROPERTY(ExplorerTableModel *tableModel READ tableModel CONSTANT)
        Q_PROPERTY(QString positionSummary READ positionSummary NOTIFY positionSummaryChanged)

    public:
        explicit ExplorerViewModel(
            application::ExplorePosition &explorePosition,
            QObject *parent = nullptr);

        ExplorerTableModel *tableModel() { return &m_tableModel; }

        [[nodiscard]] const QString &positionSummary() const { return m_positionSummary; }

    public slots:
        void indexClicked(const QModelIndex &index);

    signals:
        // Property change signals
        void positionSummaryChanged();

    private slots:
        // Connected to the explore-position use case
        void onExplored(const csrt::domain::PositionMoves &position);

    private:
        void initConnections();

        void updatePositionSummary(const domain::PositionStats &position);

        application::ExplorePosition &m_explorePosition;
        ExplorerTableModel m_tableModel;

        QString m_positionSummary = "Position summary will appear here.";
    };
}; // namespace csrt::presentation

#endif //CHESSREPO_EXPLORER_VIEWMODEL_H
