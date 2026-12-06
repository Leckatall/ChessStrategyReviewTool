/**
 * @file
 * Tests for ui::BoardGraphicsView, on a real session, use case and view model.
 */

#include "test_board_graphics_view.h"

#include <utility>
#include <vector>
#include <QGraphicsItem>
#include <QScrollBar>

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
    const Square A8(1, 8);
    const Square H1(8, 1);
    const Square E2(5, 2);
    const Square E4(5, 4);

    // A shown 400x400 board on a real session, recording what the view reports.
    struct Fixture {
        Session session;
        PlayOnBoard playOnBoard{session};
        BoardViewModel viewModel{playOnBoard};
        BoardGraphicsView view{&viewModel};
        std::vector<Square> clicked;
        std::vector<std::pair<Square, Square>> drawn;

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

        // The viewport position of @p square's centre, computed independently of the view's own
        // mapping, so an error in that mapping fails the test.
        [[nodiscard]] QPoint centreOf(const Square &square) const {
            const int column = view.isFlipped() ? FILE_COUNT - square.file() : square.file() - 1;
            const int row = view.isFlipped() ? square.rank() - 1 : RANK_COUNT - square.rank();
            const qreal x = (column + 0.5) * BoardGraphicsView::SQUARE_SCENE_SIZE;
            const qreal y = (row + 0.5) * BoardGraphicsView::SQUARE_SCENE_SIZE;
            return view.mapFromScene(QPointF(x, y));
        }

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
    void TestBoardGraphicsView::leftClickReportsSquare() {
        Fixture f;
        QVERIFY(QTest::qWaitForWindowExposed(&f.view));

        QTest::mouseClick(f.view.viewport(), Qt::LeftButton, {}, f.centreOf(A8));

        QCOMPARE(f.clicked.size(), 1u);
        QVERIFY(f.clicked.front() == A8);
    }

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

    void TestBoardGraphicsView::rightClickSameSquareReportsNothing() {
        Fixture f;
        QVERIFY(QTest::qWaitForWindowExposed(&f.view));

        QTest::mouseClick(f.view.viewport(), Qt::RightButton, {}, f.centreOf(E2));

        QVERIFY(f.drawn.empty());
        QVERIFY(f.clicked.empty());
    }

    void TestBoardGraphicsView::showsStartingPieces() {
        const Fixture f;

        QCOMPARE(f.countItems(BoardGraphicsView::ItemRole::Piece), 32);
    }

    void TestBoardGraphicsView::arrowAppearsAfterDraw() {
        Fixture f;
        QCOMPARE(f.countItems(BoardGraphicsView::ItemRole::Arrow), 0);

        f.viewModel.handleArrowDrawn(E2, E4);

        QCOMPARE(f.countItems(BoardGraphicsView::ItemRole::Arrow), 1);
    }

    void TestBoardGraphicsView::itemRolesListedBottomToTop() {
        using Role = BoardGraphicsView::ItemRole;
        QVERIFY(Role::Square < Role::Label);
        QVERIFY(Role::Label < Role::Selection);
        QVERIFY(Role::Selection < Role::Target);
        QVERIFY(Role::Target < Role::Piece);
        QVERIFY(Role::Piece < Role::Arrow);
    }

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

    void TestBoardGraphicsView::sizeHintIgnoresScene() {
        const Fixture f;

        QCOMPARE(f.view.sizeHint(), BoardGraphicsView::DEFAULT_SIZE);
    }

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
