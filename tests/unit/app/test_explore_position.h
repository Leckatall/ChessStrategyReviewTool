/**
 * @file
 * Tests for application::ExplorePosition.
 */

#ifndef CHESSREPO_TEST_EXPLORE_POSITION_H
#define CHESSREPO_TEST_EXPLORE_POSITION_H

#include <QtTest/QtTest>

namespace csrt::test {
    /**
     * Tests of application::ExplorePosition: which replies and errors from the port it publishes.
     * Each case runs the use case on a FakeOpeningExplorer, which answers when the test says.
     */
    class TestExplorePosition : public QObject {
        Q_OBJECT
    private slots:
        void forwardsRequestToPort();
        void publishesReplyToLatestRequest();
        void dropsReplyToEarlierRequest();
        void publishesFailureOfLatestRequest();
        void dropsFailureOfEarlierRequest();
        void publishesReplyDeliveredDuringRequest();
    };
} // namespace csrt::test

#endif //CHESSREPO_TEST_EXPLORE_POSITION_H
