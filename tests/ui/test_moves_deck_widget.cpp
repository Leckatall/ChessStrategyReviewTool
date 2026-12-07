/**
 * @file
 * Tests for ui::MovesDeck, in one window shown for all the cases. Most cases only set moves on
 * the deck and check nothing; testEmittingMove() is the one that verifies behaviour.
 */

#include <QMainWindow>
#include <QtTest/QtTest>

#include "components/repertoire/moves_deck.h"
#include "types/collections.h"
#include "types/position/position_stats.h"

namespace csrt::test {
    /**
     * Tests of ui::MovesDeck: setting move cards, and the signal a clicked card emits. The cases
     * share one deck in one shown window.
     */
    class TestMovesDeckWidget : public QObject {
        Q_OBJECT

    private slots:
        void initTestCase();
        void cleanupTestCase();
        void init();
        void cleanup();

        void testEmptyDeck();

        void testSettingCard();

        void testSettingSomeCards();

        void testSettingManyCards();

        void testClearingCards();

        void testEmittingMove();

    private:
        domain::MoveData createTestMoveData(
            const domain::UCIMove &move,
            const domain::PositionStats &stats = {3, 1, 1, 1});

        QMainWindow *m_window;     ///< The shown window. Owned here; deleted in cleanupTestCase().
        ui::MovesDeck *m_moveDeck; ///< The deck under test, the window's central widget.
        QList<domain::MoveData> m_cards; ///< The moves a case last set on the deck.
    };

    /**
     * Runs once before the cases: shows a 300x500 window with the deck as its central widget, and
     * waits up to 5 seconds for it to be exposed.
     */
    void TestMovesDeckWidget::initTestCase() {
        qDebug() << "Starting TestMovesDeckWidget...";
        m_window = new QMainWindow();
        m_window->setGeometry(300, 300, 300, 500);
        m_moveDeck = new ui::MovesDeck(m_window);
        m_moveDeck->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        m_window->setCentralWidget(m_moveDeck);
        m_window->show();
        QVERIFY(QTest::qWaitForWindowExposed(m_window, 5000));
    }

    /** Runs once after the cases: deletes the deck and the window. */
    void TestMovesDeckWidget::cleanupTestCase() {
        delete m_moveDeck;
        delete m_window;
    }

    /** Runs before each case. Does nothing. */
    void TestMovesDeckWidget::init() {}

    /** Runs after each case: shows the deck again. */
    void TestMovesDeckWidget::cleanup() {
        m_moveDeck->show();
    }

    /** Empty: checks nothing. */
    void TestMovesDeckWidget::testEmptyDeck() {}

    /** Sets one card on the deck. Checks nothing beyond that this doesn't crash. */
    void TestMovesDeckWidget::testSettingCard() {
        m_cards.clear();
        m_cards.append(createTestMoveData({"e2e4"}));
        m_moveDeck->setMoves(m_cards);
    }

    /** Sets three cards on the deck. Checks nothing beyond that this doesn't crash. */
    void TestMovesDeckWidget::testSettingSomeCards() {
        m_cards.clear();
        m_cards.append(createTestMoveData({"e2e4"}));
        m_cards.append(createTestMoveData({"f2f4"}));
        m_cards.append(createTestMoveData({"a2a4"}));
        m_moveDeck->setMoves(m_cards);
    }

    /** Sets 100 cards on the deck. Checks nothing beyond that this doesn't crash. */
    void TestMovesDeckWidget::testSettingManyCards() {
        m_cards.clear();
        for (int i = 0; i < 100; i++) {
            m_cards.append(createTestMoveData({"e2e4"}));
        }
        m_moveDeck->setMoves(m_cards);
    }

    /** Sets an empty list of cards. Checks nothing beyond that this doesn't crash. */
    void TestMovesDeckWidget::testClearingCards() {
        m_moveDeck->setMoves({});
    }

    /** Clicking the deck's card emits ui::MovesDeck::moveClicked() once, with the first move. */
    void TestMovesDeckWidget::testEmittingMove() {
        QList<domain::MoveData> cards;
        domain::UCIMove card1Move{"a2a4"};
        cards.append(createTestMoveData(card1Move));
        cards.append(createTestMoveData({"b2b4"}));
        cards.append(createTestMoveData({"c2c4"}));
        m_moveDeck->setMoves(cards);
        QSignalSpy spy(m_moveDeck, &ui::MovesDeck::moveClicked);
        QTest::mouseClick(m_moveDeck->moveCard(), Qt::LeftButton);
        QCOMPARE(spy.count(), 1);
        QVERIFY(spy.takeFirst().at(0).value<domain::MoveData>().uci == card1Move);
    }

    /**
     * Returns @p move with @p stats. Not the createTestMoveData() of support/repertoire_builders.h,
     * which takes no arguments and returns a fixed move.
     */
    domain::MoveData TestMovesDeckWidget::createTestMoveData(
        const domain::UCIMove &move,
        const domain::PositionStats &stats) {
        return domain::MoveData(move, stats);
    }

} // namespace csrt::test
QTEST_MAIN(csrt::test::TestMovesDeckWidget)
#include "test_moves_deck_widget.moc"
