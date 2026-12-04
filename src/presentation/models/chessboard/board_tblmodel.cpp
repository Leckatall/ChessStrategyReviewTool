//
// Created by Lecka on 04/03/2025.
//

#include "board_tblmodel.h"

#include <QColor>
#include <QDebug>

#include "types/uci_move.h"

namespace csrt::presentation {
    QVariant BoardTblModel::headerData(
        const int section,
        const Qt::Orientation orientation,
        const int role) const {
        if (role == Qt::DisplayRole) {
            if (orientation == Qt::Horizontal) {
                // Return column labels A-H
                return QString(QChar('A' + section));
            }
            if (orientation == Qt::Vertical) {
                // Return row labels 1-8
                return QString::number(section + 1);
            }
        }
        return {};
    }

    bool BoardTblModel::setData(const QModelIndex &index, const QVariant &value, const int role) {
        emit dataChanged(index, index);
        return QAbstractTableModel::setData(index, value, role);
    }

    QVariant BoardTblModel::data(const QModelIndex &index, int role) const {
        if (!index.isValid()) {
            return {};
        }
        if (role == Qt::DisplayRole) {
            const auto square = indexToSquare(index);
            return QVariant::fromValue(SquareData(
                m_board.pieceAt(square),
                square.is_light(),
                m_selectedSquare == index,
                m_targetSquares.contains(index)));
        }
        if (role == Qt::TextAlignmentRole)
            return Qt::AlignCenter;
        return {};
    }

    Qt::ItemFlags BoardTblModel::flags(const QModelIndex &index) const {
        Qt::ItemFlags flags = Qt::ItemIsEnabled;
        if (m_board.isEnabledSquare(indexToSquare(index))) {
            flags = flags | Qt::ItemIsSelectable | Qt::ItemIsDragEnabled;
        } else {
            flags = flags | Qt::ItemIsDropEnabled;
        }
        return flags;
    }

    void BoardTblModel::setState(const domain::Board &board) {
        m_board = board;
        emitUpdate();
    }

    void BoardTblModel::emitUpdate() {
        emit dataChanged(createIndex(0, 0), createIndex(7, 7));
    }

    void BoardTblModel::trySelect(const QModelIndex &index) {
        if (m_board.isEnabledSquare(indexToSquare(index))) {
            select(index);
        }
    }

    void BoardTblModel::select(const QModelIndex &index) {
        // Select clicked square
        m_selectedSquare = index;
        auto square = data(index).value<SquareData>();
        square.isSelected = true;
        setData(index, QVariant::fromValue(square));

        // Target all the legal target squares
        m_targetSquares.clear();
        for (auto targetSquare : m_board.legalTargetsFrom(indexToSquare(index))) {
            target(squareToIndex(targetSquare.toChessLib()));
        }
    }

    void BoardTblModel::target(const QModelIndex &index) {
        m_targetSquares << index;
        auto square = data(index).value<SquareData>();
        square.isHighlighted = true;
        setData(index, QVariant::fromValue(square));
    }

    void BoardTblModel::deselect(const QModelIndex &index) {
        auto square = data(index).value<SquareData>();
        square.isSelected = false;
        square.isHighlighted = false;
        setData(index, QVariant::fromValue(square));
    }

    void BoardTblModel::clearSelection() {
        deselect(m_selectedSquare);
        m_selectedSquare = {};
        for (auto targ : m_targetSquares) {
            deselect(targ);
        }
        m_targetSquares = {};
    }

} // namespace csrt::presentation
