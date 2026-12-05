//
// Created by Lecka on 11/03/2025.
//

#include "winrate_delegate.h"

#include <QLabel>
#include <QPainter>
#include <QPainterPath>

#include "types/position/position_stats.h"
#include "utils.h"

void WinrateDelegate::paint(
    QPainter *painter,
    const QStyleOptionViewItem &option,
    const QModelIndex &index) const {
    painter->save();
    const auto posData = index.data(Qt::UserRole).value<csrt::domain::PositionStats>();

    if (posData.games == 0) {
        painter->drawText(option.rect, Qt::AlignCenter, "No games");
        return;
    }

    auto [rectW, rectD, rectB] =
        createRects(option.rect, calculateWidths(option.rect.width(), posData));
    // painter->setRenderHint(QPainter::Antialiasing);
    drawSegmentBackground(painter, rectW, QColor(255, 255, 255, 100), true);
    drawSegmentBackground(painter, rectB, QColor(0, 0, 0, 100), true);
    drawSegmentBackground(painter, rectD, QColor(150, 150, 150), false);

    drawSegmentText(
        painter,
        rectW,
        csrt::presentation::formatPercentage(posData.whiteWr()),
        Qt::black);
    drawSegmentText(
        painter,
        rectD,
        csrt::presentation::formatPercentage(posData.drawRate()),
        Qt::white);
    drawSegmentText(
        painter,
        rectB,
        csrt::presentation::formatPercentage(posData.blackWr()),
        Qt::white);
    painter->restore();
}

QSize WinrateDelegate::sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index)
    const {
    return QStyledItemDelegate::sizeHint(option, index);
}

WinrateDelegate::BarWidths WinrateDelegate::calculateWidths(
    const int totalWidth,
    const csrt::domain::PositionStats &data) {
    const int widthW = static_cast<int>(totalWidth * data.whiteWr());
    const int widthB = static_cast<int>(totalWidth * data.blackWr());
    const int widthD = totalWidth - widthW - widthB;
    return {widthW, widthD, widthB};
}

std::tuple<QRect, QRect, QRect> WinrateDelegate::createRects(
    const QRect &baseRect,
    const BarWidths &widths) {
    QRect rectW =
        baseRect.adjusted(PADDING, PADDING, -baseRect.width() + widths.white + PADDING, -PADDING);
    QRect rectD = baseRect.adjusted(
        widths.white,
        PADDING,
        -baseRect.width() + widths.white + widths.draw,
        -PADDING);
    QRect rectB =
        baseRect.adjusted(baseRect.width() - widths.black - PADDING, PADDING, -PADDING, -PADDING);
    return {rectW, rectD, rectB};
}

void WinrateDelegate::drawSegmentBackground(
    QPainter *painter,
    const QRect &rect,
    const QColor &color,
    const bool rounded) {
    painter->setPen(Qt::NoPen);
    QPainterPath path;
    if (rounded) {
        path.addRoundedRect(rect, CORNER_RADIUS, CORNER_RADIUS);
    } else {
        path.addRect(rect);
    }
    painter->fillPath(path, color);
}

void WinrateDelegate::drawSegmentText(
    QPainter *painter,
    const QRect &rect,
    const QString &text,
    const QColor &color) {
    painter->setPen(color);
    // Ensure text fits in rectangle
    const QFontMetrics fm(painter->font());
    const QString elidedText = fm.elidedText(text, Qt::ElideRight, rect.width());
    painter->drawText(rect, Qt::AlignCenter, elidedText);
}
