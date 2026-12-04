//
// Created by Lecka on 04/12/2026.
//

#ifndef CHESSREPO_TEST_EXPLORE_POSITION_H
#define CHESSREPO_TEST_EXPLORE_POSITION_H

#include <QtTest/QtTest>

namespace csrt::test {
    class TestExplorePosition : public QObject
    {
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
