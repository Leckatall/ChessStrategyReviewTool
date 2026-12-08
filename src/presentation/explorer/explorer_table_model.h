/**
 * @file
 * The opening explorer's item model: one row per move played from the explored position.
 */

#ifndef CHESSREPO_EXPLORER_TABLE_MODEL_H
#define CHESSREPO_EXPLORER_TABLE_MODEL_H
#include <QAbstractTableModel>

#include "explorer/position_moves.h"
#include "notation/position_key.h"

namespace csrt::presentation {
    /**
     * Lists the moves played from one position with their statistics, one row per move.
     *
     * data() serves these roles:
     * - `Qt::DisplayRole` and `Qt::EditRole`: the move in SAN under #MoveName, and its share of the
     *   position's games under #Popularity.
     * - `Qt::UserRole`: the move's domain::PositionStats under #Winrates, for the win-rate
     *   delegate.
     * - `Qt::TextAlignmentRole`: centred, in every column.
     */
    class ExplorerTableModel : public QAbstractTableModel {
        Q_OBJECT

    public:
        /** The table's columns, in display order. */
        enum Column {
            MoveName = 0, ///< The move in SAN.
            Popularity,   ///< The share of the position's games that played the move.
            Winrates,     ///< The move's results, drawn by a delegate from `Qt::UserRole`.
            ColumnCount   ///< The number of columns, not a column.
        };

        Q_ENUM(Column);

        /**
         * Creates an empty model, for the starting position.
         *
         * @param parent The Qt parent, or none.
         * @param orientation The orientation whose headers name the columns.
         */
        explicit ExplorerTableModel(
            QObject *parent = nullptr,
            const Qt::Orientation &orientation = Qt::Horizontal);

        /** The column names for the model's orientation, and "Row n" for the other. */
        [[nodiscard]] QVariant headerData(
            int section,
            Qt::Orientation orientation,
            int role = Qt::DisplayRole) const override;

        /** #ColumnCount for the root, and none for any child. */
        [[nodiscard]] int columnCount(const QModelIndex &parent = QModelIndex()) const override;

        /** The number of moves for the root, and none for any child. */
        [[nodiscard]] int rowCount(const QModelIndex &parent = QModelIndex()) const override;

        /** The data for @p index under @p role, as listed in the class description. */
        [[nodiscard]] QVariant data(const QModelIndex &index, int role = Qt::DisplayRole)
            const override;

        /**
         * Replaces the rows with the moves of @p position, resetting the model.
         *
         * @param position The explored position, its statistics and its moves.
         */
        void setPosition(const domain::PositionMoves &position);

    public slots:
        /**
         * Emits moveClicked() with the move in the row of @p index. Does nothing for an index
         * outside the rows.
         */
        void handleClick(const QModelIndex &index);

    signals:
        /** The user chose @p move from the table. */
        void moveClicked(const csrt::domain::UCIMove &move);

    private:
        Qt::Orientation m_orientation;
        static const QMap<Column, QString> COLUMN_NAMES;
        struct RowEntry {
            domain::UCIMove uciMove;
            domain::PositionStats stats;
        };
        domain::PositionStats m_rootStats;
        domain::PositionKey m_rootKey;
        QList<RowEntry> m_moves;
    };
} // namespace csrt::presentation

#endif //CHESSREPO_EXPLORER_TABLE_MODEL_H
