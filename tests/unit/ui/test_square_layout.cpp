/**
 * @file
 * Tests for ui::SquareLayout.
 */

#include "test_square_layout.h"

#include <QWidget>

#include "common/layouts/square_layout.h"

using csrt::ui::SquareLayout;

namespace {
    // A child that reports a fixed size hint, so the layout's own hints can be checked.
    class HintedWidget : public QWidget {
    public:
        explicit HintedWidget(QSize hint, QWidget *parent = nullptr)
            : QWidget(parent),
              m_hint(hint) {}

        [[nodiscard]] QSize sizeHint() const override { return m_hint; }

    private:
        QSize m_hint;
    };

    // A host whose square layout holds one child.
    struct Fixture {
        QWidget host;
        SquareLayout *layout = new SquareLayout(&host);
        QWidget *child = new QWidget(&host);

        Fixture() {
            layout->setContentsMargins(0, 0, 0, 0);
            layout->addWidget(child);
        }

        // Lays the child out in a host of @p size.
        void layOut(const QSize size) { layout->setGeometry(QRect(QPoint(0, 0), size)); }
    };
} // namespace

namespace csrt::test {
    void TestSquareLayout::wideAreaCentresSquareHorizontally() {
        Fixture f;

        f.layOut({500, 300});

        QCOMPARE(f.child->geometry(), QRect(100, 0, 300, 300));
    }

    void TestSquareLayout::tallAreaCentresSquareVertically() {
        Fixture f;

        f.layOut({300, 500});

        QCOMPARE(f.child->geometry(), QRect(0, 100, 300, 300));
    }

    void TestSquareLayout::marginsAreKept() {
        Fixture f;
        f.layout->setContentsMargins(10, 20, 10, 20);

        f.layOut({500, 340});

        QCOMPARE(f.child->geometry(), QRect(100, 20, 300, 300));
    }

    void TestSquareLayout::sizeHintIsSquare() {
        QWidget host;
        auto *layout = new SquareLayout(&host);
        layout->setContentsMargins(1, 2, 3, 4);
        layout->addWidget(new HintedWidget({120, 80}, &host));

        QCOMPARE(layout->sizeHint(), QSize(124, 126));
    }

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
