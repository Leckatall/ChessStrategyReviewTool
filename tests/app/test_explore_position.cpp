/**
 * @file
 * Tests for application::ExplorePosition, on a FakeOpeningExplorer.
 */

#include <vector>
#include <QtTest/QtTest>

#include "support/fake_opening_explorer.h"
#include "support/positions.h"
#include "usecases/explore_position.h"

using csrt::application::ExplorePosition;
using csrt::domain::FEN;
using csrt::domain::MoveData;
using csrt::domain::PositionMoves;
using csrt::domain::PositionStats;
using csrt::domain::UCIMove;
using csrt::test::afterE4;

namespace {
    /** Returns the first position the tests ask for: the starting position. */
    FEN positionA() {
        return FEN::startingPosition();
    }

    /** Returns the second position the tests ask for: the position after 1. e4. */
    FEN positionB() {
        return afterE4();
    }

    /**
     * Returns a reply for @p fen with statistics distinct for positionA() and for any other
     * position, so a test can tell which one was published.
     */
    PositionMoves positionFor(const FEN &fen) {
        if (fen == positionA()) {
            return {
                fen,
                PositionStats{100, 40, 30, 30},
                {MoveData{UCIMove("e2e4"), PositionStats{60, 25, 20, 15}}}};
        }
        return {
            fen,
            PositionStats{60, 25, 20, 15},
            {MoveData{UCIMove("e7e5"), PositionStats{30, 12, 10, 8}}}};
    }

    /** Records what an ExplorePosition publishes, in order. */
    struct Recorder {
        std::vector<PositionMoves> explored; ///< Every ExplorePosition::explored() position.
        std::vector<QString> failed;         ///< Every ExplorePosition::failed() message.

        /** Connects to @p useCase's signals; the connections end when @p useCase is destroyed. */
        explicit Recorder(ExplorePosition &useCase) {
            QObject::connect(
                &useCase,
                &ExplorePosition::explored,
                &useCase,
                [this](const PositionMoves &position) { explored.push_back(position); });
            QObject::connect(
                &useCase,
                &ExplorePosition::failed,
                &useCase,
                [this](const QString &message) { failed.push_back(message); });
        }
    };
} // namespace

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

    /** The use case forwards the exact requested FEN to the port, once. */
    void TestExplorePosition::forwardsRequestToPort() {
        FakeOpeningExplorer fake;
        ExplorePosition useCase(fake);

        useCase.explore(positionA());

        QCOMPARE(fake.requests.size(), 1u);
        QCOMPARE(
            QString::fromStdString(fake.requests.front()),
            QString::fromStdString(positionA()));
    }

    /**
     * On success, the use case publishes the current FEN and its position and move statistics
     * once, with no error.
     */
    void TestExplorePosition::publishesReplyToLatestRequest() {
        FakeOpeningExplorer fake;
        ExplorePosition useCase(fake);
        Recorder recorder(useCase);

        useCase.explore(positionA());
        fake.reply(positionFor(positionA()));

        QCOMPARE(recorder.explored.size(), 1u);
        const auto &published = recorder.explored.front();
        QCOMPARE(QString::fromStdString(published.fen), QString::fromStdString(positionA()));
        QVERIFY(published.stats == positionFor(positionA()).stats);
        QVERIFY(published.moves == positionFor(positionA()).moves);
        QVERIFY(recorder.failed.empty());
    }

    /**
     * A successful reply for an earlier FEN is ignored, and the reply for the current FEN is
     * published.
     */
    void TestExplorePosition::dropsReplyToEarlierRequest() {
        FakeOpeningExplorer fake;
        ExplorePosition useCase(fake);
        Recorder recorder(useCase);

        useCase.explore(positionA());
        useCase.explore(positionB());
        fake.reply(positionFor(positionA()));

        QVERIFY(recorder.explored.empty());

        fake.reply(positionFor(positionB()));

        QCOMPARE(recorder.explored.size(), 1u);
        QCOMPARE(
            QString::fromStdString(recorder.explored.front().fen),
            QString::fromStdString(positionB()));
    }

    /** An error for the current FEN publishes its message once, with no result. */
    void TestExplorePosition::publishesFailureOfLatestRequest() {
        FakeOpeningExplorer fake;
        ExplorePosition useCase(fake);
        Recorder recorder(useCase);

        useCase.explore(positionA());
        fake.fail(positionA(), QStringLiteral("msg"));

        QCOMPARE(recorder.failed.size(), 1u);
        QCOMPARE(recorder.failed.front(), QStringLiteral("msg"));
        QVERIFY(recorder.explored.empty());
    }

    /** An error for an earlier FEN is ignored. */
    void TestExplorePosition::dropsFailureOfEarlierRequest() {
        FakeOpeningExplorer fake;
        ExplorePosition useCase(fake);
        Recorder recorder(useCase);

        useCase.explore(positionA());
        useCase.explore(positionB());
        fake.fail(positionA(), QStringLiteral("msg"));

        QVERIFY(recorder.failed.empty());
    }

    // [docs: test-reply-during-request]
    /**
     * A matching reply that the port emits before OpeningExplorer::explore() returns is
     * published, the way an adapter answers from its cache.
     */
    void TestExplorePosition::publishesReplyDeliveredDuringRequest() {
        FakeOpeningExplorer fake;
        fake.immediateReply = positionFor(positionA());
        ExplorePosition useCase(fake);
        Recorder recorder(useCase);

        useCase.explore(positionA());

        QCOMPARE(recorder.explored.size(), 1u);
        QCOMPARE(
            QString::fromStdString(recorder.explored.front().fen),
            QString::fromStdString(positionA()));
    }
    // [/docs: test-reply-during-request]
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestExplorePosition)
#include "test_explore_position.moc"
