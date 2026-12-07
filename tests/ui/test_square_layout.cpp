/**
 * @file
 * Tests for ui::SquareLayout.
 */

#include <QWidget>
#include <QtTest/QtTest>

#include "common/layouts/square_layout.h"

using csrt::ui::SquareLayout;

namespace {
    /** A child that reports a fixed size hint, so the layout's own hints can be checked. */
    class HintedWidget : public QWidget {
    public:
        /** Creates the widget reporting @p hint, owned by @p parent if any. */
        explicit HintedWidget(QSize hint, QWidget *parent = nullptr)
            : QWidget(parent),
              m_hint(hint) {}

        /** Returns the hint given to the constructor. */
        [[nodiscard]] QSize sizeHint() const override { return m_hint; }

    private:
        QSize m_hint; ///< The size hint the widget reports.
    };

    /** A host whose square layout, with no margins, holds one child. */
    struct Fixture {
        QWidget host; ///< The widget the layout lays out; owns the layout and the child.
        SquareLayout *layout = new SquareLayout(&host); ///< The layout under test, owned by host.
        QWidget *child = new QWidget(&host);            ///< The one child, owned by host.

        /** Sets the layout's margins to zero and adds the child. */
        Fixture() {
            layout->setContentsMargins(0, 0, 0, 0);
            layout->addWidget(child);
        }

        /** Lays the child out in a host of @p size. */
        void layOut(const QSize size) { layout->setGeometry(QRect(QPoint(0, 0), size)); }
    };
} // namespace

namespace csrt::test {
    /** Tests of ui::SquareLayout: placing its one child as a centred square, and its size hint. */
    class TestSquareLayout : public QObject {
        Q_OBJECT
    private slots:
        void wideAreaCentresSquareHorizontally();
        void tallAreaCentresSquareVertically();
        void marginsAreKept();
        void sizeHintIsSquare();
        void secondItemReplacesFirst();
    };

    /** In a wide area, the child is a square as tall as the area, centred horizontally. */
    void TestSquareLayout::wideAreaCentresSquareHorizontally() {
        Fixture f;

        f.layOut({500, 300});

        QCOMPARE(f.child->geometry(), QRect(100, 0, 300, 300));
    }

    /** In a tall area, the child is a square as wide as the area, centred vertically. */
    void TestSquareLayout::tallAreaCentresSquareVertically() {
        Fixture f;

        f.layOut({300, 500});

        QCOMPARE(f.child->geometry(), QRect(0, 100, 300, 300));
    }

    /** The layout's margins are kept: the square fits and is centred inside them. */
    void TestSquareLayout::marginsAreKept() {
        Fixture f;
        f.layout->setContentsMargins(10, 20, 10, 20);

        f.layOut({500, 340});

        QCOMPARE(f.child->geometry(), QRect(100, 20, 300, 300));
    }

    /** The size hint is a square on the child's longer side, plus the margins. */
    void TestSquareLayout::sizeHintIsSquare() {
        QWidget host;
        auto *layout = new SquareLayout(&host);
        layout->setContentsMargins(1, 2, 3, 4);
        layout->addWidget(new HintedWidget({120, 80}, &host));

        QCOMPARE(layout->sizeHint(), QSize(124, 126));
    }

    /** Adding a second widget replaces the first, and the second is laid out as the square. */
    void TestSquareLayout::secondItemReplacesFirst() {
        Fixture f;
        auto *second = new QWidget(&f.host);

        f.layout->addWidget(second);
        f.layOut({200, 100});

        QCOMPARE(f.layout->count(), 1);
        QCOMPARE(f.layout->itemAt(0)->widget(), second);
        QCOMPARE(second->geometry(), QRect(50, 0, 100, 100));
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestSquareLayout)
#include "test_square_layout.moc"
