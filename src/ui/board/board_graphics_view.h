/**
 * @file
 * The chessboard view: squares, pieces, selection, move targets and arrows on a graphics scene.
 */

#ifndef CHESSREPO_BOARD_GRAPHICS_VIEW_H
#define CHESSREPO_BOARD_GRAPHICS_VIEW_H
#include <array>
#include <optional>
#include <vector>
#include <QColor>
#include <QGraphicsView>
#include <QPointF>
#include <QSize>
#include <QSizeF>

#include "board/board_vm.h"
#include "board_style.h"
#include "notation/arrow.h"
#include "notation/square.h"

class QGraphicsItem;
class QGraphicsRectItem;
class QPainterPath;
class QSvgRenderer;

namespace csrt::ui {
    /**
     * Shows the board described by a BoardViewModel and reports the user's clicks and drawn
     * arrows on it.
     *
     * A left click on a square emits squareClicked(). A right-drag from one square to another
     * emits arrowDrawn(). The view owns the board's orientation, which flip() turns over.
     */
    class BoardGraphicsView : public QGraphicsView {
        Q_OBJECT

    public:
        /**
         * What an item in the scene shows. Each item stores it under ITEM_ROLE_KEY.
         *
         * Listed bottom to top: an item stacks at its role's position here, so reordering the
         * roles changes which items draw over which.
         */
        enum class ItemRole { Square, Label, Selection, Target, Piece, Arrow };

        /** The QGraphicsItem::data() key under which every item stores its ItemRole. */
        static constexpr int ITEM_ROLE_KEY = 0;

        /** The QGraphicsItem::data() key under which each square item stores its square's id. */
        static constexpr int SQUARE_ID_KEY = 1;

        /**
         * The width and height of a square, in scene units. resizeEvent() scales the scene to the
         * view, so this sets the drawing's coordinates, not its size on screen.
         */
        static constexpr qreal SQUARE_SCENE_SIZE = 100;

        /** The size of the whole board, in scene units: the scene's rect, from (0, 0). */
        static constexpr QSizeF BOARD_SCENE_SIZE{
            domain::FILE_COUNT * SQUARE_SCENE_SIZE,
            domain::RANK_COUNT * SQUARE_SCENE_SIZE};

        /** The size, in pixels, that sizeHint() asks for. */
        static constexpr QSize DEFAULT_SIZE{400, 400};

        /**
         * Creates the view for @p viewModel, owned by @p parent if one is given.
         *
         * @param viewModel What to show. It must outlive this view.
         * @param parent The Qt parent, or none.
         */
        explicit BoardGraphicsView(
            const presentation::BoardViewModel *viewModel,
            QWidget *parent = nullptr);

        /** Whether the board is shown from black's side, with h1 in the top-left corner. */
        [[nodiscard]] bool isFlipped() const { return m_flipped; }

        /**
         * DEFAULT_SIZE. The board scales to any size, so this ignores the scene's size, which
         * QGraphicsView would otherwise ask for.
         */
        [[nodiscard]] QSize sizeHint() const override;

    public slots:
        /** Turns the board over. */
        void flip();

        /**
         * Shows the board from black's side if @p flipped is `true`, and from white's side
         * otherwise. Does nothing if the board is already shown that way.
         */
        void setFlipped(bool flipped);

    signals:
        /** The user left-clicked @p square. */
        void squareClicked(const csrt::domain::Square &square);

        /** The user right-dragged from @p from to a different square, @p to. */
        void arrowDrawn(const csrt::domain::Square &from, const csrt::domain::Square &to);

    protected:
        /** Scales the board to fill the view's shorter side. */
        void resizeEvent(QResizeEvent *event) override;

        /** Reports left clicks and starts right-drags. */
        void mousePressEvent(QMouseEvent *event) override;

        /** Ends right-drags. */
        void mouseReleaseEvent(QMouseEvent *event) override;

    private:
        void createSquares();
        void loadPieceRenderers();
        /** Places the squares and coordinate labels for the current orientation. */
        void layoutSquares();
        void addLabel(const QString &text, const QColor &colour, bool atTopLeft, QPointF origin);
        /** Replaces the selection, target, piece and arrow items with the view model's. */
        void rebuild();
        void addSelection();
        void addTargets();
        void addPieces();
        void addArrows();
        /**
         * Tags @p item with @p role, stacks it at its role's position in ItemRole and adds it to
         * the scene.
         */
        void addItem(QGraphicsItem *item, ItemRole role);

        /** The scene position of @p square's top-left corner: the one hand-written mapping. */
        [[nodiscard]] QPointF squareOrigin(const domain::Square &square) const;
        [[nodiscard]] QPointF squareCentre(const domain::Square &square) const;
        /**
         * A filled arrow from the centre of @p arrow's first square, its tip on the centre of its
         * second, sized by the style.
         */
        [[nodiscard]] QPainterPath arrowPath(const domain::Arrow &arrow) const;
        /** The square under @p viewportPos, if any. */
        [[nodiscard]] std::optional<domain::Square> squareAt(const QPoint &viewportPos) const;

        const presentation::BoardViewModel *m_viewModel;
        /// How the board looks: the standard style.
        BoardStyle m_style;
        QGraphicsScene *m_scene;
        bool m_flipped = false;
        /// Indexed by square id; created once.
        std::array<QGraphicsRectItem *, domain::SQUARE_COUNT> m_squareItems{};
        /// The coordinate labels, recreated on each flip.
        std::vector<QGraphicsItem *> m_labelItems;
        /// The items rebuild() recreates.
        std::vector<QGraphicsItem *> m_dynamicItems;
        /// One renderer per piece type, indexed by domain::PieceType and shared by its items.
        std::array<QSvgRenderer *, 12> m_pieceRenderers{};
        /// Where the current right-drag started, if one is in progress.
        std::optional<domain::Square> m_arrowStart;
    };
} // namespace csrt::ui

#endif //CHESSREPO_BOARD_GRAPHICS_VIEW_H
