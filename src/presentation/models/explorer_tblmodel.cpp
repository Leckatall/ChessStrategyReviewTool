//
// Created by Lecka on 04/04/2025.
//

#include "explorer_tblmodel.h"
#include "QMetaEnum"
#include "utils.h"
#include "viewmodels/explorer_viewmodel.h"

namespace csrt::presentation {
    const QMap<TableModel::Column, QString> TableModel::COLUMN_NAMES
        = {{MoveName, "Move"},
           {Popularity, "Popularity"},
           {Winrates, "Win Rates"},
           {Evaluation, "Evaluation"}};

    TableModel::TableModel(QObject *parent, const Qt::Orientation &orientation)
        : QAbstractTableModel(parent),
          m_orientation(orientation),
          m_rootFen(domain::FEN::startingPosition()) {}

    QVariant TableModel::headerData(int section, const Qt::Orientation orientation, const int role)
        const {
        if (role != Qt::DisplayRole) {
            return {};
        }

        if (orientation != m_orientation) {
            return QString("Row %1").arg(section);
        }
        if (section < ColumnCount) {
            return COLUMN_NAMES[static_cast<Column>(section)];
        }
        return {};
    }

    int TableModel::columnCount(const QModelIndex &parent) const {
        if (parent.isValid())
            return 0;
        return ColumnCount;
    }

    int TableModel::rowCount(const QModelIndex &parent) const {
        if (parent.isValid())
            return 0;
        return m_moves.size();
    }

    QVariant TableModel::data(const QModelIndex &index, int role) const {
        if (!index.isValid() || index.row() >= m_moves.size()) {
            return {};
        }
        const auto &[uciMove, stats] = m_moves[index.row()];
        if (role == Qt::DisplayRole || role == Qt::EditRole) {
            switch (static_cast<Column>(index.column())) {
            case MoveName:
                return uciToSan(m_rootFen, uciMove);
            case Popularity:
                return toPercentage(stats.games, m_rootStats.games);
            case Winrates:
                return {};
            case Evaluation:
                return 0;
            case ColumnCount:
                break;
            }
        } else if (role == Qt::UserRole) {
            if (static_cast<Column>(index.column()) == Winrates) {
                return QVariant::fromValue(stats);
            }
        } else if (role == Qt::TextAlignmentRole)
            return Qt::AlignCenter;

        return {};
    }

    void TableModel::setPosition(const domain::PositionMoves &position) {
        beginResetModel();
        m_rootFen = position.fen;
        m_rootStats = position.stats;
        m_moves.clear();
        m_moves.reserve(static_cast<qsizetype>(position.moves.size()));
        for (const auto &move : position.moves) {
            m_moves.push_back(RowEntry{move.uci, move.stats});
        }
        endResetModel();
        emit dataChanged(createIndex(0, 0), createIndex(rowCount() - 1, columnCount() - 1));
    }

    void TableModel::handleClick(const QModelIndex &index) {
        if (!index.isValid() || index.row() >= m_moves.size())
            return;
        qDebug() << "Clicked on move: " << m_moves[index.row()].uciMove;
        emit moveClicked(domain::UCIMove(m_moves[index.row()].uciMove));
    }
} // namespace csrt::presentation
