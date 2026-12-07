/**
 * @file
 * The delegate that draws the explorer table's win-rate column.
 */

#ifndef CHESSREPO_WINRATE_DELEGATE_H
#define CHESSREPO_WINRATE_DELEGATE_H
#include <QStyledItemDelegate>

namespace csrt::ui {
    /**
     * Draws a move's results as a StatsPainter bar, from the domain::PositionStats that the
     * explorer table model gives for the cell under `Qt::UserRole`.
     */
    class WinrateDelegate : public QStyledItemDelegate {
    public:
        /**
         * Creates the delegate.
         *
         * @param parent The Qt parent, or none.
         */
        explicit WinrateDelegate(QObject *parent = nullptr)
            : QStyledItemDelegate(parent) {}

        /** Draws the bar for the cell at @p index, filling its rectangle. */
        void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index)
            const override;
    };
} // namespace csrt::ui

#endif //CHESSREPO_WINRATE_DELEGATE_H
