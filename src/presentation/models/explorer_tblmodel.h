//
// Created by Lecka on 04/04/2025.
//

#ifndef EXPLORERTBLMODEL_H
#define EXPLORERTBLMODEL_H
#include <QAbstractTableModel>
#include <utility>

#include "types/position/position_moves.h"
// DEPRECATED: unused include of a data-layer header (ADR-0001).
#include "explorer/lichess_request_builder.h"

namespace csrt::domain {
    class UCIMove;
    struct PositionStats;
}

namespace csrt::presentation {
    class TableModel : public QAbstractTableModel {
        Q_OBJECT

    public:
        enum Column {
            MoveName = 0,
            Popularity,
            Winrates,
            Evaluation,
            ColumnCount
        };

        Q_ENUM(Column);

        explicit TableModel(QObject *parent = nullptr, const Qt::Orientation &orientation = Qt::Horizontal);

        [[nodiscard]] QVariant
        headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;

        [[nodiscard]] int columnCount(const QModelIndex &parent = QModelIndex()) const override;

        [[nodiscard]] int rowCount(const QModelIndex &parent = QModelIndex()) const override;

        [[nodiscard]] QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

        void setPosition(const domain::PositionMoves &position);

    public slots:
            void handleClick(const QModelIndex &index);

        signals:
            void moveClicked(const domain::UCIMove &move);

    private:
        Qt::Orientation m_orientation;
        static const QMap<Column, QString> COLUMN_NAMES;
        struct RowEntry {
            domain::UCIMove uci_move;
            domain::PositionStats stats;
        };
        domain::PositionStats m_root_stats;
        domain::FEN m_root_FEN;
        QList<RowEntry> m_moves;
    };
}



#endif //EXPLORERTBLMODEL_H
