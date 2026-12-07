/**
 * @file
 * Tests for ui::BoardGraphicsView, on a real session, use case and view model.
 */

#include <utility>
#include <vector>
#include <QGraphicsItem>
#include <QScrollBar>
#include <QtTest/QtTest>

#include "board/board_component.h"
#include "board/board_graphics_view.h"
#include "session/session.h"
#include "usecases/play_on_board.h"
#include "viewmodels/board_viewmodel.h"

using csrt::application::PlayOnBoard;
using csrt::application::Session;
using csrt::domain::FILE_COUNT;
using csrt::domain::RANK_COUNT;
using csrt::domain::Square;
using csrt::presentation::BoardViewModel;
using csrt::ui::BoardComponent;
using csrt::ui::BoardGraphicsView;

namespace {
    /// The a8 square, top left when the board is not flipped.
    const Square A8(1, 8);
    /// The h1 square, top left when the board is flipped.
    const Square H1(8, 1);
    /// The e2 square.
    const Square E2(5, 2);
    /// The e4 square.
    const Square E4(5, 4);

    /** A shown 400x400 board on a real session, recording what the view reports. */
    struct Fixture {
        Session session;                       ///< Owns the position the board shows.
        PlayOnBoard playOnBoard{session};      ///< The use case the view model plays through.
        BoardViewModel viewModel{playOnBoard}; ///< The view model the view draws.
        BoardGraphicsView view{&viewModel};    ///< The view under test.
        /// Every square BoardGraphicsView::squareClicked() reported.
        std::vector<Square> clicked;
        /// Every arrow BoardGraphicsView::arrowDrawn() reported, as (from, to).
        std::vector<std::pair<Square, Square>> drawn;

        /** Connects the recorders to the view, resizes it to 400x400 and shows it. */
        Fixture() {
            QObject::connect(
                &view,
                &BoardGraphicsView::squareClicked,
                &view,
                [this](const Square &s) { clicked.push_back(s); });
            QObject::connect(
                &view,
                &BoardGraphicsView::arrowDrawn,
                &view,
                [this](const Square &from, const Square &to) { drawn.emplace_back(from, to); });
            view.resize(400, 400);
            view.show();
        }

        /**
         * Returns the viewport position of @p square's centre, computed independently of the
         * view's own mapping, so an error in that mapping fails the test.
         */
        [[nodiscard]] QPoint centreOf(const Square &square) const {
            const int column = view.isFlipped() ? FILE_COUNT - square.file() : square.file() - 1;
            const int row = view.isFlipped() ? square.rank() - 1 : RANK_COUNT - square.rank();
            const qreal x = (column + 0.5) * BoardGraphicsView::SQUARE_SCENE_SIZE;
            const qreal y = (row + 0.5) * BoardGraphicsView::SQUARE_SCENE_SIZE;
            return view.mapFromScene(QPointF(x, y));
        }

        /** Returns how many items of the view's scene have @p role. */
        [[nodiscard]] int countItems(BoardGraphicsView::ItemRole role) const {
            int count = 0;
            for (const QGraphicsItem *item : view.scene()->items()) {
                if (item->data(BoardGraphicsView::ITEM_ROLE_KEY).toInt() ==
                    static_cast<int>(role)) {
                    ++count;
                }
            }
            return count;
        }
    };
} // namespace

namespace csrt::test {
    /**
     * Tests of ui::BoardGraphicsView, alone and inside ui::BoardComponent: clicks and arrows,
     * scene items, and sizing. Each view runs offscreen on a real application::Session,
     * application::PlayOnBoard and presentation::BoardViewModel.
     */
    class TestBoardGraphicsView : public QObject {
        Q_OBJECT
    private slots:
        void leftClickReportsSquare();
        void flippedLeftClickReportsSquare();
        void rightDragReportsArrow();
        void rightClickSameSquareReportsNothing();
        void showsStartingPieces();
        void arrowAppearsAfterDraw();
        void itemRolesListedBottomToTop();
        void noScrollbarsAfterResize();
        void sizeHintIgnoresScene();
        void boardFillsViewportWithoutMargin();
        void componentKeepsBoardSquare();
    };

    /** A left click on the top-left square reports a8, once. */
    void TestBoardGraphicsView::leftClickReportsSquare() {
        Fixture f;
        QVERIFY(QTest::qWaitForWindowExposed(&f.view));

        QTest::mouseClick(f.view.viewport(), Qt::LeftButton, {}, f.centreOf(A8));

        QCOMPARE(f.clicked.size(), 1u);
        QVERIFY(f.clicked.front() == A8);
    }

    /** Flipped, the top-left square is h1, and a click on it reports h1. */
    void TestBoardGraphicsView::flippedLeftClickReportsSquare() {
        Fixture f;
        QVERIFY(QTest::qWaitForWindowExposed(&f.view));
        f.view.flip();

        // Flipped, h1 is the top-left square, where a8 was.
        QCOMPARE(f.centreOf(H1), f.view.mapFromScene(QPointF(50, 50)));
        QTest::mouseClick(f.view.viewport(), Qt::LeftButton, {}, f.centreOf(H1));

        QCOMPARE(f.clicked.size(), 1u);
        QVERIFY(f.clicked.front() == H1);
    }

    /** A right-drag from e2 to e4 reports that arrow and no click. */
    void TestBoardGraphicsView::rightDragReportsArrow() {
        Fixture f;
        QVERIFY(QTest::qWaitForWindowExposed(&f.view));

        QTest::mousePress(f.view.viewport(), Qt::RightButton, {}, f.centreOf(E2));
        QTest::mouseRelease(f.view.viewport(), Qt::RightButton, {}, f.centreOf(E4));

        QCOMPARE(f.drawn.size(), 1u);
        QVERIFY(f.drawn.front().first == E2);
        QVERIFY(f.drawn.front().second == E4);
        QVERIFY(f.clicked.empty());
    }

    /** A right click without a drag reports neither an arrow nor a click. */
    void TestBoardGraphicsView::rightClickSameSquareReportsNothing() {
        Fixture f;
        QVERIFY(QTest::qWaitForWindowExposed(&f.view));

        QTest::mouseClick(f.view.viewport(), Qt::RightButton, {}, f.centreOf(E2));

        QVERIFY(f.drawn.empty());
        QVERIFY(f.clicked.empty());
    }

    /** The starting position shows 32 piece items. */
    void TestBoardGraphicsView::showsStartingPieces() {
        const Fixture f;

        QCOMPARE(f.countItems(BoardGraphicsView::ItemRole::Piece), 32);
    }

    /** An arrow item appears once the view model draws an arrow, and none before. */
    void TestBoardGraphicsView::arrowAppearsAfterDraw() {
        Fixture f;
        QCOMPARE(f.countItems(BoardGraphicsView::ItemRole::Arrow), 0);

        f.viewModel.handleArrowDrawn(E2, E4);

        QCOMPARE(f.countItems(BoardGraphicsView::ItemRole::Arrow), 1);
    }

    /**
     * BoardGraphicsView::ItemRole is listed bottom to top, as the scene stacks its items. This
     * checks the enum's order, not the stacking of a scene. Retire this test if an item's Z value
     * stops being its role's position in BoardGraphicsView::ItemRole.
     */
    void TestBoardGraphicsView::itemRolesListedBottomToTop() {
        using Role = BoardGraphicsView::ItemRole;
        QVERIFY(Role::Square < Role::Label);
        QVERIFY(Role::Label < Role::Selection);
        QVERIFY(Role::Selection < Role::Target);
        QVERIFY(Role::Target < Role::Piece);
        QVERIFY(Role::Piece < Role::Arrow);
    }

    /**
     * Resized to 300x500, the view shows no scroll bars, and the board fits inside the viewport
     * and fills its width.
     */
    void TestBoardGraphicsView::noScrollbarsAfterResize() {
        Fixture f;
        QVERIFY(QTest::qWaitForWindowExposed(&f.view));

        f.view.resize(300, 500);
        QTRY_COMPARE(f.view.viewport()->size(), QSize(300, 500));

        QVERIFY(!f.view.horizontalScrollBar()->isVisible());
        QVERIFY(!f.view.verticalScrollBar()->isVisible());
        // The board's corners, its far edges being exclusive like the viewport's.
        const QPoint topLeft = f.view.mapFromScene(f.view.sceneRect().topLeft());
        const QPoint bottomRight = f.view.mapFromScene(f.view.sceneRect().bottomRight());
        QVERIFY(topLeft.x() >= 0 && topLeft.y() >= 0);
        QVERIFY(bottomRight.x() <= 300 && bottomRight.y() <= 500);
        // It fills the narrower side.
        QCOMPARE(bottomRight.x() - topLeft.x(), 300);
    }

    /** The size hint is BoardGraphicsView::DEFAULT_SIZE, whatever the scene's size. */
    void TestBoardGraphicsView::sizeHintIgnoresScene() {
        const Fixture f;

        QCOMPARE(f.view.sizeHint(), BoardGraphicsView::DEFAULT_SIZE);
    }

    /** At 400x400, the board's corners are the viewport's corners. */
    void TestBoardGraphicsView::boardFillsViewportWithoutMargin() {
        Fixture f;
        QVERIFY(QTest::qWaitForWindowExposed(&f.view));
        QCOMPARE(f.view.viewport()->size(), QSize(400, 400));

        constexpr QSizeF SCENE_SIZE = BoardGraphicsView::BOARD_SCENE_SIZE;
        QCOMPARE(f.view.mapFromScene(QPointF(0, 0)), QPoint(0, 0));
        QCOMPARE(
            f.view.mapFromScene(QPointF(SCENE_SIZE.width(), SCENE_SIZE.height())),
            QPoint(400, 400));
    }

    /**
     * Inside ui::BoardComponent, the view stays square in wide and tall windows, and the
     * component can shrink below the scene's size.
     */
    void TestBoardGraphicsView::componentKeepsBoardSquare() {
        Session session;
        PlayOnBoard playOnBoard(session);
        BoardViewModel viewModel(playOnBoard);
        BoardComponent component(&viewModel);
        component.resize(900, 500);
        component.show();
        QVERIFY(QTest::qWaitForWindowExposed(&component));
        const auto *view = component.findChild<BoardGraphicsView *>();
        QVERIFY(view);

        QCOMPARE(view->width(), view->height());

        component.resize(500, 900);
        QTRY_COMPARE(component.size(), QSize(500, 900));
        QCOMPARE(view->width(), view->height());
        QVERIFY(
            component.minimumSizeHint().height() < BoardGraphicsView::BOARD_SCENE_SIZE.height());
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestBoardGraphicsView)
#include "test_board_graphics_view.moc"
