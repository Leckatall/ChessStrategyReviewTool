/**
 * @file
 * Tests for ui::ExplorerComponent.
 */

#ifndef CHESSREPO_TEST_EXPLORER_COMPONENT_H
#define CHESSREPO_TEST_EXPLORER_COMPONENT_H

#include <QtTest/QtTest>

namespace csrt::test {
    /**
     * Tests of ui::ExplorerComponent: playing moves from the table, the summary label, and the
     * table's columns. Each component runs offscreen on a real application::Session and
     * presentation::ExplorerViewModel over a FakeOpeningExplorer.
     */
    class TestExplorerComponent : public QObject {
        Q_OBJECT
    private slots:
        void clickOnRowPlaysMove();
        void summaryLabelShowsExploredPosition();
        void startingPositionShownWithoutAMove();
        void winRatesColumnFillsWidth();
        void columnsNotResizableByDragging();
    };
} // namespace csrt::test

#endif //CHESSREPO_TEST_EXPLORER_COMPONENT_H
