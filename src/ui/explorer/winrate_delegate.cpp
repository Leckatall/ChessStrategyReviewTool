/**
 * @file
 * Drawing of the explorer table's win-rate column.
 */

#include "winrate_delegate.h"

#include "common/stats/stats_painter.h"

namespace csrt::ui {
    void WinrateDelegate::paint(
        QPainter *painter,
        const QStyleOptionViewItem &option,
        const QModelIndex &index) const {
        const auto stats = index.data(Qt::UserRole).value<domain::PositionStats>();
        painter->save();
        StatsPainter::paint(painter, option.rect, stats);
        painter->restore();
    }
} // namespace csrt::ui
