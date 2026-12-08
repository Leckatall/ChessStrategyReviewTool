/**
 * @file
 * The opening explorer's item model.
 */

#include "explorer_table_model.h"

#include "chess/moves.h"
#include "notation/fen.h"
#include "utils.h"

namespace csrt::presentation {
    const QMap<ExplorerTableModel::Column, QString> ExplorerTableModel::COLUMN_NAMES =
        {{MoveName, "Move"}, {Popularity, "Popularity"}, {Winrates, "Win Rates"}};

    ExplorerTableModel::ExplorerTableModel(QObject *parent, const Qt::Orientation &orientation)
        : QAbstractTableModel(parent),
          m_orientation(orientation),
          m_rootKey(domain::FEN::startingPosition()) {}

    QVariant ExplorerTableModel::headerData(
        int section,
        const Qt::Orientation orientation,
        const int role) const {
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

    int ExplorerTableModel::columnCount(const QModelIndex &parent) const {
        if (parent.isValid())
            return 0;
        return ColumnCount;
    }

    int ExplorerTableModel::rowCount(const QModelIndex &parent) const {
        if (parent.isValid())
            return 0;
        return m_moves.size();
    }

    QVariant ExplorerTableModel::data(const QModelIndex &index, int role) const {
        if (!index.isValid() || index.row() >= m_moves.size()) {
            return {};
        }
        const auto &[uciMove, stats] = m_moves[index.row()];
        if (role == Qt::DisplayRole || role == Qt::EditRole) {
            switch (static_cast<Column>(index.column())) {
            case MoveName:
                // A move with no SAN in the explored position shows as its UCI text.
                return QString::fromStdString(
                    domain::san(m_rootKey, uciMove).value_or(uciMove.value()));
            case Popularity:
                return toPercentage(stats.games, m_rootStats.games);
            case Winrates:
            case ColumnCount:
                return {};
            }
        } else if (role == Qt::UserRole) {
            if (static_cast<Column>(index.column()) == Winrates) {
                return QVariant::fromValue(stats);
            }
        } else if (role == Qt::TextAlignmentRole)
            return Qt::AlignCenter;

        return {};
    }

    void ExplorerTableModel::setPosition(const domain::PositionMoves &position) {
        beginResetModel();
        m_rootKey = position.key;
        m_rootStats = position.stats;
        m_moves.clear();
        m_moves.reserve(static_cast<qsizetype>(position.moves.size()));
        for (const auto &move : position.moves) {
            m_moves.push_back(RowEntry{move.uci, move.stats});
        }
        endResetModel();
    }

    void ExplorerTableModel::handleClick(const QModelIndex &index) {
        if (!index.isValid() || index.row() >= m_moves.size())
            return;
        emit moveClicked(domain::UCIMove(m_moves[index.row()].uciMove));
    }
} // namespace csrt::presentation
