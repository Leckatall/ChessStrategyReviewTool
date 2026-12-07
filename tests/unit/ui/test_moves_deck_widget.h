/**
 * @file
 * Tests for ui::MovesDeck.
 */

#ifndef CHESSREPO_TEST_MOVES_DECK_WIDGET_H
#define CHESSREPO_TEST_MOVES_DECK_WIDGET_H
#include <QMainWindow>
#include <QtTest/QtTest>

#include "components/repertoire/move_card.h"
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
} // namespace csrt::test

#endif //CHESSREPO_TEST_MOVES_DECK_WIDGET_H
