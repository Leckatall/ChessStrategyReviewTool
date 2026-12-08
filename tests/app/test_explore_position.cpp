/**
 * @file
 * Tests for application::ExplorePosition, on a real session and a FakeOpeningExplorer.
 */

#include <vector>
#include <QtTest/QtTest>

#include "session/session.h"
#include "support/fake_opening_explorer.h"
#include "support/positions.h"
#include "usecases/explore_position.h"

using csrt::application::ExplorePosition;
using csrt::application::Session;
using csrt::domain::FEN;
using csrt::domain::MoveData;
using csrt::domain::PositionKey;
using csrt::domain::PositionMoves;
using csrt::domain::PositionStats;
using csrt::domain::UCIMove;
using csrt::test::afterE4;
using csrt::test::FakeOpeningExplorer;

namespace {
    /** Returns the first position the tests explore: the starting position. */
    PositionKey positionA() {
        return PositionKey(FEN::startingPosition());
    }

    /** Returns the second position the tests explore: the position after 1. e4. */
    PositionKey positionB() {
        return PositionKey(afterE4());
    }

    /**
     * Returns a reply for @p position with statistics distinct for positionA() and for any other
     * position, so a test can tell which one was published.
     */
    PositionMoves positionFor(const PositionKey &position) {
        if (position == positionA()) {
            return {
                position,
                PositionStats{100, 40, 30, 30},
                {MoveData{UCIMove("e2e4"), PositionStats{60, 25, 20, 15}}}};
        }
        return {
            position,
            PositionStats{60, 25, 20, 15},
            {MoveData{UCIMove("e7e5"), PositionStats{30, 12, 10, 8}}}};
    }

    /** Returns @p position as a QString, for QCOMPARE. */
    QString text(const PositionKey &position) {
        return QString::fromStdString(position.value());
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

    /**
     * A session at the starting position, a fake explorer, the use case under test, which asks
     * for positionA() as it is built, and a recorder of what the use case publishes.
     */
    struct Fixture {
        Session session;                            ///< Owns the position the use case explores.
        FakeOpeningExplorer explorer;               ///< Records requests; answers when told to.
        ExplorePosition useCase{session, explorer}; ///< The use case under test.
        Recorder recorder{useCase};                 ///< What the use case has published.

        /** Plays 1. e4 on the session, moving it to positionB(). */
        void moveToB() { QVERIFY(session.playMove(UCIMove("e2e4"))); }
    };
} // namespace

namespace csrt::test {
    /**
     * Tests of application::ExplorePosition: which positions it asks the port for as the
     * session's position changes, which replies and errors it publishes and keeps, and the moves
     * it plays. Each case runs the use case on a real application::Session and a
     * FakeOpeningExplorer, which answers when the test says.
     */
    class TestExplorePosition : public QObject {
        Q_OBJECT
    private slots:
        void requestsStartingPositionOnConstruction();
        void positionChangeRequestsNewPosition();
        void repeatedPositionChangeRequestsNothing();
        void exploreAsksAgainForSamePosition();
        void publishesReplyToLatestRequest();
        void publishesReplyForSamePositionAtAnotherMoveNumber();
        void dropsReplyToEarlierRequest();
        void publishesFailureOfLatestRequest();
        void dropsFailureOfEarlierRequest();
        void publishesReplyDeliveredDuringRequest();
        void keepsReplyDeliveredDuringConstruction();
        void latestResultHoldsLastPublished();
        void playMovePlaysLegalMove();
        void playMoveRefusesIllegalMove();
    };

    /** Building the use case asks the port for the session's starting position, once. */
    void TestExplorePosition::requestsStartingPositionOnConstruction() {
        const Fixture f;

        QCOMPARE(f.explorer.requests.size(), 1u);
        QCOMPARE(text(f.explorer.requests.front()), text(positionA()));
    }

    /** A change of the session's position asks the port for the new position, once. */
    void TestExplorePosition::positionChangeRequestsNewPosition() {
        Fixture f;

        f.moveToB();

        QCOMPARE(f.explorer.requests.size(), 2u);
        QCOMPARE(text(f.explorer.requests.back()), text(positionB()));
    }

    /** A repeated Session::positionChanged() for the last requested position asks nothing more. */
    void TestExplorePosition::repeatedPositionChangeRequestsNothing() {
        Fixture f;
        f.moveToB();
        const auto before = f.explorer.requests.size();

        emit f.session.positionChanged();

        QCOMPARE(f.explorer.requests.size(), before);
    }

    /** ExplorePosition::explore() asks again for the current position, though it was asked for. */
    void TestExplorePosition::exploreAsksAgainForSamePosition() {
        Fixture f;

        f.useCase.explore();

        QCOMPARE(f.explorer.requests.size(), 2u);
        QCOMPARE(text(f.explorer.requests.back()), text(positionA()));
    }

    /**
     * On success, the use case publishes the position key and the position and move statistics
     * once, with no error.
     */
    void TestExplorePosition::publishesReplyToLatestRequest() {
        Fixture f;

        f.explorer.reply(positionFor(positionA()));

        QCOMPARE(f.recorder.explored.size(), 1u);
        const auto &published = f.recorder.explored.front();
        QCOMPARE(text(published.key), text(positionA()));
        QVERIFY(published.stats == positionFor(positionA()).stats);
        QVERIFY(published.moves == positionFor(positionA()).moves);
        QVERIFY(f.recorder.failed.empty());
    }

    /**
     * A reply for the starting position answers the request after 1.Nf3 Nf6 2.Ng1 Ng8 because
     * the position key ignores the move counters.
     */
    void TestExplorePosition::publishesReplyForSamePositionAtAnotherMoveNumber() {
        Fixture f;
        QVERIFY(f.session.playMove(UCIMove("g1f3")));
        QVERIFY(f.session.playMove(UCIMove("g8f6")));
        QVERIFY(f.session.playMove(UCIMove("f3g1")));
        QVERIFY(f.session.playMove(UCIMove("f6g8")));

        QVERIFY(f.session.board().fen() != FEN::startingPosition());
        QCOMPARE(f.explorer.requests.size(), 5u);
        QCOMPARE(text(f.explorer.requests.back()), text(positionA()));

        f.explorer.reply(positionFor(positionA()));

        QCOMPARE(f.recorder.explored.size(), 1u);
        QCOMPARE(text(f.recorder.explored.front().key), text(positionA()));
    }

    /**
     * A successful reply for an earlier position is ignored, and the reply for the current one is
     * published.
     */
    void TestExplorePosition::dropsReplyToEarlierRequest() {
        Fixture f;
        f.moveToB();

        f.explorer.reply(positionFor(positionA()));

        QVERIFY(f.recorder.explored.empty());

        f.explorer.reply(positionFor(positionB()));

        QCOMPARE(f.recorder.explored.size(), 1u);
        QCOMPARE(text(f.recorder.explored.front().key), text(positionB()));
    }

    /** An error for the current position publishes its message once, with no result. */
    void TestExplorePosition::publishesFailureOfLatestRequest() {
        Fixture f;

        f.explorer.fail(positionA(), QStringLiteral("msg"));

        QCOMPARE(f.recorder.failed.size(), 1u);
        QCOMPARE(f.recorder.failed.front(), QStringLiteral("msg"));
        QVERIFY(f.recorder.explored.empty());
    }

    /** An error for an earlier position is ignored. */
    void TestExplorePosition::dropsFailureOfEarlierRequest() {
        Fixture f;
        f.moveToB();

        f.explorer.fail(positionA(), QStringLiteral("msg"));

        QVERIFY(f.recorder.failed.empty());
    }

    // [docs: test-reply-during-request]
    /**
     * A matching reply that the port emits before OpeningExplorer::explore() returns is
     * published, the way an adapter answers from its cache.
     */
    void TestExplorePosition::publishesReplyDeliveredDuringRequest() {
        Fixture f;
        f.explorer.immediateReply = positionFor(positionA());

        f.useCase.explore();

        QCOMPARE(f.recorder.explored.size(), 1u);
        QCOMPARE(text(f.recorder.explored.front().key), text(positionA()));
    }
    // [/docs: test-reply-during-request]

    /**
     * A reply that the port emits while the use case is being built, before anything can listen,
     * is kept in ExplorePosition::latestResult().
     */
    void TestExplorePosition::keepsReplyDeliveredDuringConstruction() {
        Session session;
        FakeOpeningExplorer explorer;
        explorer.immediateReply = positionFor(positionA());

        const ExplorePosition useCase(session, explorer);

        QVERIFY(useCase.latestResult().has_value());
        QCOMPARE(text(useCase.latestResult()->key), text(positionA()));
    }

    /**
     * ExplorePosition::latestResult() is empty until a result is published, then holds it, and a
     * dropped reply for an earlier position doesn't replace it.
     */
    void TestExplorePosition::latestResultHoldsLastPublished() {
        Fixture f;
        QVERIFY(!f.useCase.latestResult().has_value());

        f.explorer.reply(positionFor(positionA()));
        QVERIFY(f.useCase.latestResult().has_value());
        QCOMPARE(text(f.useCase.latestResult()->key), text(positionA()));

        f.moveToB();
        f.explorer.reply(positionFor(positionA()));
        QCOMPARE(text(f.useCase.latestResult()->key), text(positionA()));
        QVERIFY(f.useCase.latestResult()->stats == positionFor(positionA()).stats);

        f.explorer.reply(positionFor(positionB()));
        QCOMPARE(text(f.useCase.latestResult()->key), text(positionB()));
    }

    /** A legal move is played on the session, and the new position is asked for. */
    void TestExplorePosition::playMovePlaysLegalMove() {
        Fixture f;

        QVERIFY(f.useCase.playMove(UCIMove("e2e4")));

        QVERIFY(f.session.board().fen() == afterE4());
        QCOMPARE(text(f.explorer.requests.back()), text(positionB()));
    }

    /**
     * A move that isn't legal in the current position, such as one from a list for an earlier
     * position, is refused: the position stays and nothing more is asked for.
     */
    void TestExplorePosition::playMoveRefusesIllegalMove() {
        Fixture f;
        f.moveToB();
        const auto before = f.explorer.requests.size();

        QVERIFY(!f.useCase.playMove(UCIMove("d2d4")));

        QVERIFY(f.session.board().fen() == afterE4());
        QCOMPARE(f.explorer.requests.size(), before);
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestExplorePosition)
#include "test_explore_position.moc"
