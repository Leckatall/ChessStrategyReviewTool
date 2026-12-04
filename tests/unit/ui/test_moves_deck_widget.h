//
// Created by Lecka on 20/09/2025.
//

#ifndef CHESSREPO_TEST_MOVES_DECK_WIDGET_H
#define CHESSREPO_TEST_MOVES_DECK_WIDGET_H
#include <QMainWindow>
#include <QtTest/QtTest>

#include "components/repertoire/move_card.h"
#include "components/repertoire/moves_deck.h"
#include "types/collections.h"
#include "types/position/position_stats.h"

namespace csrt::test {
    class TestMovesDeckWidget : public QObject
    {
        Q_OBJECT

    private slots:
        void initTestCase();    // Runs once before all tests
        void cleanupTestCase(); // Runs once after all tests
        void init();            // Runs before each test
        void cleanup();         // Runs after each test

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

        QMainWindow *m_window;
        ui::MovesDeck *m_moveDeck;
        QList<domain::MoveData> m_cards;
    };
} // namespace csrt::test

#endif //CHESSREPO_TEST_MOVES_DECK_WIDGET_H
