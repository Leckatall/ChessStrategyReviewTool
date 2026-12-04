//
// Created by Lecka on 20/09/2025.
//

#include "test_moves_deck_widget.h"

#include <QMainWindow>

namespace csrt::test {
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

    void TestMovesDeckWidget::cleanupTestCase() {
        delete m_moveDeck;
        delete m_window;
    }

    void TestMovesDeckWidget::init() {}

    void TestMovesDeckWidget::cleanup() {
        m_moveDeck->show();
    }

    void TestMovesDeckWidget::testEmptyDeck() {}

    void TestMovesDeckWidget::testSettingCard() {
        m_cards.clear();
        m_cards.append(createTestMoveData({"e2e4"}));
        m_moveDeck->setMoves(m_cards);
    }

    void TestMovesDeckWidget::testSettingSomeCards() {
        m_cards.clear();
        m_cards.append(createTestMoveData({"e2e4"}));
        m_cards.append(createTestMoveData({"f2f4"}));
        m_cards.append(createTestMoveData({"a2a4"}));
        m_moveDeck->setMoves(m_cards);
    }

    void TestMovesDeckWidget::testSettingManyCards() {
        m_cards.clear();
        for (int i = 0; i < 100; i++) {
            m_cards.append(createTestMoveData({"e2e4"}));
        }
        m_moveDeck->setMoves(m_cards);
    }

    void TestMovesDeckWidget::testClearingCards() {
        m_moveDeck->setMoves({});
    }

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

    domain::MoveData TestMovesDeckWidget::createTestMoveData(
        const domain::UCIMove &move,
        const domain::PositionStats &stats) {
        return domain::MoveData(move, stats);
    }

} // namespace csrt::test
QTEST_MAIN(csrt::test::TestMovesDeckWidget)
#include "test_moves_deck_widget.moc"