//
// Created by Lecka on 13/06/2025.
//

#ifndef STATS_PAINTER_H
#define STATS_PAINTER_H
#include <utility>
#include <QPainter>
#include <QWidget>

// DEPRECATED: includes the legacy csrt::models header, which sits outside the layers (ADR-0001 debt).
#include "models/datatypes.h"
#include "models/explorer_tblmodel.h"

// DEPRECATED: declared outside namespace csrt::ui.
class StatsPainter
{
public:
    static void paint(QPainter *painter, QRect rect, const csrt::domain::PositionStats &stats);

private:
    static constexpr int PADDING = 5;
    static constexpr int CORNER_RADIUS = 5;
    static constexpr double MIN_DRAW_RATE_DISPLAY = 0.03;

    // Helper struct for width calculations
    struct BarWidths
    {
        int white;
        int draw;
        int black;
    };

    [[nodiscard]] static BarWidths calculateWidths(
        int totalWidth,
        const csrt::domain::PositionStats &data);

    static std::tuple<QRect, QRect, QRect> createRects(
        const QRect &baseRect,
        const BarWidths &widths);

    static void drawSegmentBackground(
        QPainter *painter,
        const QRect &rect,
        const QColor &color,
        bool rounded);

    static void drawSegmentText(
        QPainter *painter,
        const QRect &rect,
        const QString &text,
        const QColor &color);
};

// DEPRECATED: declared outside namespace csrt::ui.
class StatsWidget : public QWidget
{
    Q_OBJECT

public:
    explicit StatsWidget(csrt::domain::PositionStats stats, QWidget *parent = nullptr)
        : QWidget(parent),
          m_stats(std::move(stats)) {}

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter painter(this);
        StatsPainter::paint(&painter, rect(), m_stats);
    }

private:
    csrt::domain::PositionStats m_stats;
};

#endif //STATS_PAINTER_H
