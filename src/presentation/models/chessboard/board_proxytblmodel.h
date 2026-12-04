//
// Created by Lecka on 09/03/2025.
//

#ifndef BOARDTBLPROXYMODEL_H
#define BOARDTBLPROXYMODEL_H

#include <chess.hpp>
#include <QSortFilterProxyModel>

#include "chess/primitives.h"

namespace csrt::presentation {
    class BoardProxyTblModel : public QSortFilterProxyModel
    {
    public:
        explicit BoardProxyTblModel(QObject *parent = nullptr)
            : QSortFilterProxyModel(parent),
              m_whiteOnBottom(true) {}

        [[nodiscard]] QModelIndex mapFromSource(const QModelIndex &sourceIndex) const override;
        domain::Square sourceIndexToSquare(const QModelIndex &sourceIndex) const;

        [[nodiscard]] QModelIndex mapToSource(const QModelIndex &proxyIndex) const override;
        [[nodiscard]] QModelIndex squareToIndex(domain::Square square) const;

        void flip() {
            m_whiteOnBottom = !m_whiteOnBottom;
            invalidate();
        }

    private:
        bool m_whiteOnBottom;
    };
} // namespace csrt::presentation

#endif //BOARDTBLPROXYMODEL_H
