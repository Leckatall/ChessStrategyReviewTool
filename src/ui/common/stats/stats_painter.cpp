/**
 * @file
 * Drawing of the white/draw/black results bar.
 */

#include "stats_painter.h"

#include <QPainterPath>

#include "utils.h"

namespace csrt::ui {
    void StatsPainter::paint(QPainter *painter, QRect rect, const domain::PositionStats &stats) {
        if (stats.games == 0) {
            painter->drawText(rect, Qt::AlignCenter, "No games");
            return;
        }

        auto [rectW, rectD, rectB] = createRects(rect, calculateWidths(rect.width(), stats));
        // painter->setRenderHint(QPainter::Antialiasing);
        drawSegmentBackground(painter, rectW, QColor(255, 255, 255), true);
        drawSegmentBackground(painter, rectB, QColor(0, 0, 0), true);
        drawSegmentBackground(painter, rectD, QColor(150, 150, 150), false);

        drawSegmentText(painter, rectW, presentation::formatPercentage(stats.whiteWr()), Qt::black);
        drawSegmentText(
            painter,
            rectD,
            presentation::formatPercentage(stats.drawRate()),
            Qt::white);
        drawSegmentText(painter, rectB, presentation::formatPercentage(stats.blackWr()), Qt::white);
    }

    StatsPainter::BarWidths StatsPainter::calculateWidths(
        int totalWidth,
        const domain::PositionStats &data) {
        const int widthW = static_cast<int>(totalWidth * data.whiteWr());
        const int widthB = static_cast<int>(totalWidth * data.blackWr());
        const int widthD = totalWidth - widthW - widthB;
        return {widthW, widthD, widthB};
    }

    std::tuple<QRect, QRect, QRect> StatsPainter::createRects(
        const QRect &baseRect,
        const BarWidths &widths) {
        QRect rectW =
            baseRect
                .adjusted(PADDING, PADDING, -baseRect.width() + widths.white + PADDING, -PADDING);
        QRect rectD = baseRect.adjusted(
            widths.white,
            PADDING,
            -baseRect.width() + widths.white + widths.draw,
            -PADDING);
        QRect rectB =
            baseRect
                .adjusted(baseRect.width() - widths.black - PADDING, PADDING, -PADDING, -PADDING);
        return {rectW, rectD, rectB};
    }

    void StatsPainter::drawSegmentBackground(
        QPainter *painter,
        const QRect &rect,
        const QColor &color,
        bool rounded) {
        painter->setPen(Qt::NoPen);
        QPainterPath path;
        if (rounded) {
            path.addRoundedRect(rect, CORNER_RADIUS, CORNER_RADIUS);
        } else {
            path.addRect(rect);
        }
        painter->fillPath(path, color);
    }

    void StatsPainter::drawSegmentText(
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
} // namespace csrt::ui
