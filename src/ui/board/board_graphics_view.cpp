/**
 * @file
 * The chessboard view's scene building and mouse handling.
 */

#include "board_graphics_view.h"

#include <algorithm>
#include <cmath>
#include <ranges>
#include <utility>
#include <QFont>
#include <QGraphicsEllipseItem>
#include <QGraphicsPathItem>
#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QGraphicsSimpleTextItem>
#include <QGraphicsSvgItem>
#include <QMouseEvent>
#include <QPainterPath>
#include <QPolygonF>
#include <QSvgRenderer>
#include <QTransform>

namespace csrt::ui {
    namespace {
        bool isDark(const domain::Square &square) {
            // a1 (0 + 0) is dark.
            return (square.file() + square.rank()) % 2 == 0;
        }
    } // namespace

    BoardGraphicsView::BoardGraphicsView(
        const presentation::BoardViewModel *viewModel,
        QWidget *parent)
        : QGraphicsView(parent),
          m_viewModel(viewModel),
          m_scene(new QGraphicsScene(this)) {
        m_scene->setSceneRect(QRectF(QPointF(0, 0), BOARD_SCENE_SIZE));
        setScene(m_scene);
        // [docs: no-scroll-bars-or-frame]
        // The board always fits the view, so it never needs to scroll.
        setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        setFrameShape(QFrame::NoFrame);
        // [/docs: no-scroll-bars-or-frame]
        setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
        setDragMode(NoDrag);
        // [docs: no-context-menu]
        // A context menu would interrupt a right-drag.
        setContextMenuPolicy(Qt::NoContextMenu);
        // [/docs: no-context-menu]

        loadPieceRenderers();
        createSquares();
        layoutSquares();

        connect(
            m_viewModel,
            &presentation::BoardViewModel::changed,
            this,
            &BoardGraphicsView::rebuild);
        rebuild();
    }

    void BoardGraphicsView::flip() {
        m_flipped = !m_flipped;
        layoutSquares();
        rebuild();
    }

    void BoardGraphicsView::setFlipped(const bool flipped) {
        if (flipped != m_flipped) {
            flip();
        }
    }

    QSize BoardGraphicsView::sizeHint() const {
        return DEFAULT_SIZE;
    }

    // [docs: scale-to-viewport]
    void BoardGraphicsView::resizeEvent(QResizeEvent *event) {
        QGraphicsView::resizeEvent(event);
        // Scaled by hand rather than with fitInView(), which leaves a margin around the board.
        const qreal scale = std::min(
            viewport()->width() / BOARD_SCENE_SIZE.width(),
            viewport()->height() / BOARD_SCENE_SIZE.height());
        setTransform(QTransform::fromScale(scale, scale));
    }
    // [/docs: scale-to-viewport]

    void BoardGraphicsView::mousePressEvent(QMouseEvent *event) {
        // No item is movable or selectable, so the base implementation has nothing to do.
        const auto square = squareAt(event->position().toPoint());
        if (!square) {
            return;
        }
        if (event->button() == Qt::LeftButton) {
            emit squareClicked(*square);
        } else if (event->button() == Qt::RightButton) {
            m_arrowStart = square;
        }
    }

    void BoardGraphicsView::mouseReleaseEvent(QMouseEvent *event) {
        if (event->button() != Qt::RightButton || !m_arrowStart) {
            return;
        }
        const auto start = *m_arrowStart;
        m_arrowStart.reset();
        const auto end = squareAt(event->position().toPoint());
        if (end && !(*end == start)) {
            emit arrowDrawn(start, *end);
        }
    }

    void BoardGraphicsView::loadPieceRenderers() {
        // Parented to the scene, so they outlive the items that share them.
        for (auto [index, renderer] : std::views::enumerate(m_pieceRenderers)) {
            const auto type = static_cast<domain::PieceType>(index);
            renderer = new QSvgRenderer(m_style.pieceResource(type), m_scene);
        }
    }

    void BoardGraphicsView::createSquares() {
        for (int id = 0; id < domain::SQUARE_COUNT; ++id) {
            const auto square = domain::Square::fromIndex(id);
            auto *item = new QGraphicsRectItem(0, 0, SQUARE_SCENE_SIZE, SQUARE_SCENE_SIZE);
            item->setPen(Qt::NoPen);
            item->setBrush(isDark(square) ? m_style.darkSquareColour : m_style.lightSquareColour);
            item->setData(SQUARE_ID_KEY, id);
            addItem(item, ItemRole::Square);
            m_squareItems.at(id) = item;
        }
    }

    void BoardGraphicsView::layoutSquares() {
        qDeleteAll(m_labelItems);
        m_labelItems.clear();

        const int bottomRank = m_flipped ? domain::RANK_COUNT - 1 : 0;
        const int leftFile = m_flipped ? domain::FILE_COUNT - 1 : 0;
        for (int id = 0; id < domain::SQUARE_COUNT; ++id) {
            const auto square = domain::Square::fromIndex(id);
            const QPointF origin = squareOrigin(square);
            m_squareItems.at(id)->setPos(origin);

            const QColor colour = isDark(square) ? m_style.labelOnDarkSquareColour :
                                                   m_style.labelOnLightSquareColour;
            if (square.rank() == bottomRank) {
                addLabel(QString(QChar('A' + square.file())), colour, false, origin);
            }
            if (square.file() == leftFile) {
                addLabel(QString::number(square.rank() + 1), colour, true, origin);
            }
        }
    }

    void BoardGraphicsView::addLabel(
        const QString &text,
        const QColor &colour,
        const bool atTopLeft,
        const QPointF origin) {
        auto *label = new QGraphicsSimpleTextItem(text);
        QFont font(m_style.labelFontFamily);
        font.setPixelSize(m_style.labelSceneFontSize);
        font.setBold(m_style.labelBold);
        label->setFont(font);
        label->setBrush(colour);
        const qreal padding = m_style.labelScenePadding;
        const QRectF bounds = label->boundingRect();
        const QPointF offset = atTopLeft ? QPointF(padding, padding) :
                                           QPointF(
                                               SQUARE_SCENE_SIZE - bounds.width() - padding,
                                               SQUARE_SCENE_SIZE - bounds.height() - padding);
        label->setPos(origin + offset);
        addItem(label, ItemRole::Label);
        m_labelItems.push_back(label);
    }

    void BoardGraphicsView::rebuild() {
        qDeleteAll(m_dynamicItems);
        m_dynamicItems.clear();
        addSelection();
        addTargets();
        addPieces();
        addArrows();
    }

    void BoardGraphicsView::addSelection() {
        const auto selected = m_viewModel->selectedSquare();
        if (!selected) {
            return;
        }
        auto *item = new QGraphicsRectItem(0, 0, SQUARE_SCENE_SIZE, SQUARE_SCENE_SIZE);
        item->setPen(Qt::NoPen);
        item->setBrush(m_style.selectionColour);
        item->setPos(squareOrigin(*selected));
        addItem(item, ItemRole::Selection);
        m_dynamicItems.push_back(item);
    }

    void BoardGraphicsView::addTargets() {
        const qreal radius = m_style.targetRadiusInSquares * SQUARE_SCENE_SIZE;
        for (const auto &target : m_viewModel->targetSquares()) {
            auto *item = new QGraphicsEllipseItem(-radius, -radius, 2 * radius, 2 * radius);
            item->setPen(Qt::NoPen);
            item->setBrush(m_style.targetColour);
            item->setPos(squareCentre(target));
            addItem(item, ItemRole::Target);
            m_dynamicItems.push_back(item);
        }
    }

    void BoardGraphicsView::addPieces() {
        for (const auto &piece : m_viewModel->pieces()) {
            const auto index = static_cast<std::size_t>(piece.type);
            if (index >= m_pieceRenderers.size()) {
                continue;
            }
            QSvgRenderer *renderer = m_pieceRenderers.at(index);
            auto *item = new QGraphicsSvgItem();
            item->setSharedRenderer(renderer);
            item->setScale(SQUARE_SCENE_SIZE / renderer->defaultSize().width());
            item->setPos(squareOrigin(piece.square));
            addItem(item, ItemRole::Piece);
            m_dynamicItems.push_back(item);
        }
    }

    void BoardGraphicsView::addArrows() {
        for (const auto &arrow : m_viewModel->arrows()) {
            auto *item = new QGraphicsPathItem(arrowPath(arrow));
            item->setPen(Qt::NoPen);
            item->setBrush(m_style.arrowColour(arrow.kind));
            addItem(item, ItemRole::Arrow);
            m_dynamicItems.push_back(item);
        }
    }

    // [docs: stack-by-role]
    void BoardGraphicsView::addItem(QGraphicsItem *item, const ItemRole role) {
        item->setData(ITEM_ROLE_KEY, std::to_underlying(role));
        item->setZValue(std::to_underlying(role));
        m_scene->addItem(item);
    }
    // [/docs: stack-by-role]

    QPointF BoardGraphicsView::squareOrigin(const domain::Square &square) const {
        if (m_flipped) {
            return {
                (domain::FILE_COUNT - 1 - square.file()) * SQUARE_SCENE_SIZE,
                square.rank() * SQUARE_SCENE_SIZE};
        }
        return {
            square.file() * SQUARE_SCENE_SIZE,
            (domain::RANK_COUNT - 1 - square.rank()) * SQUARE_SCENE_SIZE};
    }

    QPointF BoardGraphicsView::squareCentre(const domain::Square &square) const {
        return squareOrigin(square) + QPointF(SQUARE_SCENE_SIZE / 2, SQUARE_SCENE_SIZE / 2);
    }

    QPainterPath BoardGraphicsView::arrowPath(const domain::Arrow &arrow) const {
        const QPointF from = squareCentre(arrow.from);
        const QPointF to = squareCentre(arrow.to);
        const qreal shaftWidth = m_style.arrowShaftWidthInSquares * SQUARE_SCENE_SIZE;
        const qreal headWidth = m_style.arrowHeadWidthInSquares * SQUARE_SCENE_SIZE;
        const qreal headLength = m_style.arrowHeadLengthInSquares * SQUARE_SCENE_SIZE;

        const QPointF delta = to - from;
        const qreal length = std::hypot(delta.x(), delta.y());
        const QPointF along = delta / length;
        const QPointF across(-along.y(), along.x());
        const QPointF headBase = from + along * (length - headLength);
        const QPointF shaft = across * (shaftWidth / 2);
        const QPointF head = across * (headWidth / 2);

        QPainterPath path;
        path.addPolygon(
            QPolygonF{
                from + shaft,
                headBase + shaft,
                headBase + head,
                to,
                headBase - head,
                headBase - shaft,
                from - shaft,
            });
        path.closeSubpath();
        return path;
    }

    // [docs: find-clicked-square]
    std::optional<domain::Square> BoardGraphicsView::squareAt(const QPoint &viewportPos) const {
        const QPointF scenePos = mapToScene(viewportPos);
        const QList<QGraphicsItem *> items = m_scene->items(scenePos);
        for (const QGraphicsItem *item : items) {
            if (item->data(ITEM_ROLE_KEY).toInt() == std::to_underlying(ItemRole::Square)) {
                return domain::Square::fromIndex(item->data(SQUARE_ID_KEY).toInt());
            }
        }
        return std::nullopt;
    }
    // [/docs: find-clicked-square]
} // namespace csrt::ui
