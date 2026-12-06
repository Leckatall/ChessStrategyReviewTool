/**
 * @file
 * A layout that keeps its one widget square.
 */

#ifndef CHESSREPO_SQUARE_LAYOUT_H
#define CHESSREPO_SQUARE_LAYOUT_H
#include <QLayout>

namespace csrt::ui {
    /**
     * Gives its one item the largest square that fits the layout's area, centred in it.
     *
     * The rest of the area is left to whatever is behind the layout, so the item is only ever
     * as big as its square content. Adding a second item replaces the first, which is deleted.
     */
    class SquareLayout : public QLayout {
    public:
        /** Creates the layout, installed on @p parent if one is given. */
        explicit SquareLayout(QWidget *parent = nullptr);
        ~SquareLayout() override;
        SquareLayout(const SquareLayout &) = delete;
        SquareLayout &operator=(const SquareLayout &) = delete;

        /** Sets @p item as the layout's item, replacing and deleting any earlier one. */
        void addItem(QLayoutItem *item) override;
        /** 1 when the layout has an item, otherwise 0. */
        [[nodiscard]] int count() const override;
        /** The item at @p index, which can only be 0; null if there is none. */
        [[nodiscard]] QLayoutItem *itemAt(int index) const override;
        /** Removes the item at @p index and hands it to the caller; null if there is none. */
        QLayoutItem *takeAt(int index) override;

        /** The item's size hint, widened to a square, plus the margins. */
        [[nodiscard]] QSize sizeHint() const override;
        /** The item's minimum size, widened to a square, plus the margins. */
        [[nodiscard]] QSize minimumSize() const override;
        /** The layout can use extra space in both directions. */
        [[nodiscard]] Qt::Orientations expandingDirections() const override;
        /** Places the item in the largest square centred in @p rect, inside the margins. */
        void setGeometry(const QRect &rect) override;

    private:
        /** Widens @p size to a square and adds the margins. */
        [[nodiscard]] QSize squareWithMargins(QSize size) const;

        QLayoutItem *m_item = nullptr;
    };
} // namespace csrt::ui

#endif //CHESSREPO_SQUARE_LAYOUT_H
