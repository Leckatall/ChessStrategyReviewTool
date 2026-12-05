//
// Created by Lecka on 04/03/2025.
//

#ifndef CHESSBOARD_H
#define CHESSBOARD_H

#include "chess.hpp"
#include <utility>

#include <QAbstractTableModel>

#include "chess/board.h"
#include "types/uci_move.h"
// DEPRECATED: includes the legacy csrt::models header, which sits outside the layers
// (ADR-0001 debt).
#include "models/datatypes.h"

// DEPRECATED: declared outside namespace csrt::presentation.
struct SquareData {
    csrt::domain::PieceType piece;
    bool isLight;
    bool isSelected = false;
    bool isHighlighted = false;

    explicit SquareData(
        const csrt::domain::PieceType p = {},
        const bool l = false,
        const bool s = false,
        const bool h = false)
        : piece(p),
          isLight(l),
          isSelected(s),
          isHighlighted(h) {}
};

Q_DECLARE_METATYPE(SquareData);

namespace csrt::presentation {
    // MAYBE: Could also implment a SquareModel
    // so the flow would be BoardModel->get(index)->action();
    class BoardTblModel : public QAbstractTableModel {
        Q_OBJECT

    public:
        explicit BoardTblModel(const domain::Board &board, QObject *parent = nullptr)
            : QAbstractTableModel(parent),
              m_board(board) {}

        // Helper methods
        [[nodiscard]] QModelIndex squareToIndex(const chess::Square &square) const {
            return index(square.rank(), square.file());
        }
        [[nodiscard]] static chess::Square indexToSquare(const QModelIndex &index) {
            return {index.row() * 8 + index.column()};
        }

        // Get table info
        [[nodiscard]] int rowCount(const QModelIndex &parent) const override { return 8; }

        [[nodiscard]] int columnCount(const QModelIndex &parent) const override { return 8; }

        [[nodiscard]] QVariant data(const QModelIndex &index, int role = Qt::DisplayRole)
            const override;

        [[nodiscard]] Qt::ItemFlags flags(const QModelIndex &index) const override;

        [[nodiscard]] QVariant headerData(
            int section,
            Qt::Orientation orientation,
            int role = Qt::DisplayRole) const override;

        // Set table info
        bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole)
            override;

        [[nodiscard]] bool squareSelected() const { return m_selectedSquare.isValid(); }
        [[nodiscard]] QModelIndex selectedSquare() const { return m_selectedSquare; }

        void trySelect(const QModelIndex &index);

        void clearSelection();

        void beginUpdate() { beginResetModel(); }
        void endUpdate() { endResetModel(); }

    public slots:

        void setState(const domain::Board &board);

        void emitUpdate();

    private:
        void select(const QModelIndex &index);

        void target(const QModelIndex &index);

        void deselect(const QModelIndex &index);

        domain::Board m_board;

        QModelIndex m_selectedSquare = {};
        QSet<QModelIndex> m_targetSquares;
    };
} // namespace csrt::presentation

#endif //CHESSBOARD_H
