/**
 * @file
 * Draws a position's results as a white/draw/black bar, and a widget that shows one.
 */

#ifndef CHESSREPO_STATS_PAINTER_H
#define CHESSREPO_STATS_PAINTER_H
#include <tuple>
#include <utility>
#include <QMetaType>
#include <QPainter>
#include <QWidget>

// After <QMetaType>: position_stats.h uses Q_DECLARE_METATYPE without including it.
#include "types/position/position_stats.h"

namespace csrt::ui {
    /** Draws a position's results as a bar of white wins, draws and black wins. */
    class StatsPainter {
    public:
        /**
         * Draws @p stats as a bar filling @p rect, each segment as wide as its share of the games
         * and labelled with its percentage. Draws "No games" instead when there are none.
         * Leaves the painter's pen changed.
         *
         * @param painter The painter to draw with.
         * @param rect Where to draw the bar.
         * @param stats The results to draw.
         */
        static void paint(QPainter *painter, QRect rect, const domain::PositionStats &stats);

    private:
        static constexpr int PADDING = 5;
        static constexpr int CORNER_RADIUS = 5;
        static constexpr double MIN_DRAW_RATE_DISPLAY = 0.03;

        // Helper struct for width calculations
        struct BarWidths {
            int white;
            int draw;
            int black;
        };

        [[nodiscard]] static BarWidths calculateWidths(
            int totalWidth,
            const domain::PositionStats &data);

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

    /** Shows one position's results as a StatsPainter bar filling the widget. */
    class StatsWidget : public QWidget {
        Q_OBJECT

    public:
        /**
         * Creates a widget showing @p stats.
         *
         * @param stats The results to show.
         * @param parent The Qt parent, or none.
         */
        explicit StatsWidget(domain::PositionStats stats, QWidget *parent = nullptr)
            : QWidget(parent),
              m_stats(std::move(stats)) {}

    protected:
        /** Draws the bar over the whole widget. */
        void paintEvent(QPaintEvent *) override {
            QPainter painter(this);
            StatsPainter::paint(&painter, rect(), m_stats);
        }

    private:
        domain::PositionStats m_stats;
    };
} // namespace csrt::ui

#endif //CHESSREPO_STATS_PAINTER_H
