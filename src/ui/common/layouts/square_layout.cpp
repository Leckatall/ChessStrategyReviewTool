/**
 * @file
 * The square layout's geometry.
 */

#include "square_layout.h"

#include <algorithm>

namespace csrt::ui {
    SquareLayout::SquareLayout(QWidget *parent)
        : QLayout(parent) {}

    SquareLayout::~SquareLayout() {
        delete m_item;
    }

    void SquareLayout::addItem(QLayoutItem *item) {
        delete m_item;
        m_item = item;
        invalidate();
    }

    int SquareLayout::count() const {
        return m_item ? 1 : 0;
    }

    QLayoutItem *SquareLayout::itemAt(const int index) const {
        return index == 0 ? m_item : nullptr;
    }

    QLayoutItem *SquareLayout::takeAt(const int index) {
        if (index != 0) {
            return nullptr;
        }
        QLayoutItem *item = m_item;
        m_item = nullptr;
        invalidate();
        return item;
    }

    QSize SquareLayout::sizeHint() const {
        return squareWithMargins(m_item ? m_item->sizeHint() : QSize());
    }

    QSize SquareLayout::minimumSize() const {
        return squareWithMargins(m_item ? m_item->minimumSize() : QSize());
    }

    Qt::Orientations SquareLayout::expandingDirections() const {
        return Qt::Horizontal | Qt::Vertical;
    }

    void SquareLayout::setGeometry(const QRect &rect) {
        QLayout::setGeometry(rect);
        if (!m_item) {
            return;
        }
        const QRect area = rect.marginsRemoved(contentsMargins());
        const int side = std::min(area.width(), area.height());
        QRect square(0, 0, side, side);
        square.moveCenter(area.center());
        m_item->setGeometry(square);
    }

    QSize SquareLayout::squareWithMargins(const QSize size) const {
        const int side = std::max({size.width(), size.height(), 0});
        const QMargins margins = contentsMargins();
        return {side + margins.left() + margins.right(), side + margins.top() + margins.bottom()};
    }
} // namespace csrt::ui
