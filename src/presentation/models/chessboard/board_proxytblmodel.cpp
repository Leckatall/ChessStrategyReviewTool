//
// Created by Lecka on 09/03/2025.
//

#include "board_proxytblmodel.h"

namespace csrt::presentation {
    QModelIndex BoardProxyTblModel::mapFromSource(const QModelIndex &sourceIndex) const {
        if (!sourceIndex.isValid())
            return {};

        int row = sourceIndex.row();
        if (m_whiteOnBottom) {
            row = sourceModel()->rowCount() - 1 - sourceIndex.row();
        }
        return createIndex(row, sourceIndex.column(), sourceIndex.internalPointer());
    }

    domain::Square BoardProxyTblModel::sourceIndexToSquare(const QModelIndex &sourceIndex) const {
        if (!sourceIndex.isValid())
            return {};

        return {sourceIndex.column(), m_whiteOnBottom ? sourceIndex.row() : 7 - sourceIndex.row()};
    }

    QModelIndex BoardProxyTblModel::mapToSource(const QModelIndex &proxyIndex) const {
        if (!proxyIndex.isValid())
            return {};
        int row = proxyIndex.row();
        if (m_whiteOnBottom) {
            row = sourceModel()->rowCount() - 1 - proxyIndex.row();
        }
        return sourceModel()->index(row, proxyIndex.column());
    }

    QModelIndex BoardProxyTblModel::squareToIndex(const domain::Square square) const {
        if (!sourceModel())
            return {};

        return index(m_whiteOnBottom ? 7 - square.rank() : square.rank(), square.file());
    }
} // namespace csrt::presentation
