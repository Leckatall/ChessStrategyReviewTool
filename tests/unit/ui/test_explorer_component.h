/**
 * @file
 * Tests for ui::ExplorerComponent.
 */

#ifndef CHESSREPO_TEST_EXPLORER_COMPONENT_H
#define CHESSREPO_TEST_EXPLORER_COMPONENT_H

#include <QtTest/QtTest>

namespace csrt::test {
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
