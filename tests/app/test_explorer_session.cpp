/**
 * @file
 * Tests for application::ExplorerSession, on a FakeOpeningExplorer.
 */

#include <utility>
#include <vector>
#include <QtTest/QtTest>

#include "session/explorer_session.h"
#include "support/fake_opening_explorer.h"
#include "support/positions.h"

using csrt::application::ExplorerSession;
using csrt::domain::FEN;
using csrt::domain::MoveData;
using csrt::domain::PositionKey;
using csrt::domain::PositionMoves;
using csrt::domain::PositionStats;
using csrt::domain::UCIMove;
using csrt::test::afterE4;
using csrt::test::FakeOpeningExplorer;

namespace {
    /** Returns the first position the tests ask for: the starting position. */
    PositionKey positionA() {
        return PositionKey(FEN::startingPosition());
    }

    /** Returns the second position the tests ask for: the position after 1. e4. */
    PositionKey positionB() {
        return PositionKey(afterE4());
    }

    /**
     * Returns a reply for @p position with @p games games and one move, so a test can tell two
     * replies for the same position apart by their game count.
     */
    PositionMoves replyFor(const PositionKey &position, const int games = 100) {
        return {
            position,
            PositionStats{games, games / 2, games / 4, games - games / 2 - games / 4},
            {MoveData{UCIMove("g1f3"), PositionStats{games, games / 2, games / 4, 0}}}};
    }

    /** Returns @p position as a QString, for QCOMPARE. */
    QString text(const PositionKey &position) {
        return QString::fromStdString(position.value());
    }

    /** Records what an ExplorerSession announces, in order. */
    struct Recorder {
        std::vector<PositionMoves> ready; ///< Every ExplorerSession::resultReady() position.
        /// Every ExplorerSession::failed() position and message.
        std::vector<std::pair<PositionKey, QString>> failed;

        /** Connects to @p session's signals; the connections end when @p session is destroyed. */
        explicit Recorder(ExplorerSession &session) {
            QObject::connect(
                &session,
                &ExplorerSession::resultReady,
                &session,
                [this](const PositionMoves &position) { ready.push_back(position); });
            QObject::connect(
                &session,
                &ExplorerSession::failed,
                &session,
                [this](const PositionKey &position, const QString &message) {
                    failed.emplace_back(position, message);
                });
        }
    };

    /**
     * A fake explorer, the explorer session under test over it, which asks for nothing until
     * told to, and a recorder of what the session announces.
     */
    struct Fixture {
        FakeOpeningExplorer explorer;      ///< Records requests; answers when told to.
        ExplorerSession session{explorer}; ///< The explorer session under test.
        Recorder recorder{session};        ///< What the session has announced.
    };
} // namespace

namespace csrt::test {
    /**
     * Tests of application::ExplorerSession: which positions it asks the port for, which it
     * answers from stored results, and how it stores replies and failures, whatever their order.
     * Each case runs the session on a FakeOpeningExplorer, which answers when the test says.
     */
    class TestExplorerSession : public QObject {
        Q_OBJECT
    private slots:
        void exploreAsksForUnknownPosition();
        void exploreSkipsPendingPosition();
        void exploreAnswersStoredPosition();
        void exploreAnswersStoredPositionDuringRefresh();
        void refreshAsksForStoredPosition();
        void refreshAsksForPendingPosition();
        void storesAndAnnouncesReply();
        void storesRepliesArrivingOutOfOrder();
        void laterReplyReplacesResult();
        void storesUnrequestedReply();
        void failureKeepsStoredResult();
        void exploreAsksAgainAfterFailure();
        void storesReplyDeliveredDuringRequest();
    };

    /** ExplorerSession::explore() asks the port once for a position it knows nothing of. */
    void TestExplorerSession::exploreAsksForUnknownPosition() {
        Fixture f;

        f.session.explore(positionA());

        QCOMPARE(f.explorer.requests.size(), 1u);
        QCOMPARE(text(f.explorer.requests.front()), text(positionA()));
        QVERIFY(f.session.isPending(positionA()));
        QVERIFY(!f.session.result(positionA()).has_value());
    }

    /**
     * ExplorerSession::explore() asks nothing for a position whose request is pending, and
     * announces nothing until the reply arrives.
     */
    void TestExplorerSession::exploreSkipsPendingPosition() {
        Fixture f;
        f.session.explore(positionA());

        f.session.explore(positionA());

        QCOMPARE(f.explorer.requests.size(), 1u);
        QVERIFY(f.recorder.ready.empty());
    }

    /**
     * ExplorerSession::explore() answers a position that has a stored result with that result,
     * through ExplorerSession::resultReady() before it returns, and asks the port nothing.
     */
    void TestExplorerSession::exploreAnswersStoredPosition() {
        Fixture f;
        f.session.explore(positionA());
        f.explorer.reply(replyFor(positionA()));

        f.session.explore(positionA());

        QCOMPARE(f.explorer.requests.size(), 1u);
        QCOMPARE(f.recorder.ready.size(), 2u);
        QVERIFY(f.recorder.ready.back() == replyFor(positionA()));
    }

    /**
     * While a refresh of a position with a stored result is pending, ExplorerSession::explore()
     * answers with the stored result and asks the port nothing more.
     */
    void TestExplorerSession::exploreAnswersStoredPositionDuringRefresh() {
        Fixture f;
        f.session.explore(positionA());
        f.explorer.reply(replyFor(positionA()));
        f.session.refresh(positionA());

        f.session.explore(positionA());

        QCOMPARE(f.explorer.requests.size(), 2u);
        QCOMPARE(f.recorder.ready.size(), 2u);
        QVERIFY(f.recorder.ready.back() == replyFor(positionA()));
        QVERIFY(f.session.isPending(positionA()));
    }

    /**
     * ExplorerSession::refresh() asks the port for a position that has a stored result, and the
     * position is pending again.
     */
    void TestExplorerSession::refreshAsksForStoredPosition() {
        Fixture f;
        f.session.explore(positionA());
        f.explorer.reply(replyFor(positionA()));

        f.session.refresh(positionA());

        QCOMPARE(f.explorer.requests.size(), 2u);
        QCOMPARE(text(f.explorer.requests.back()), text(positionA()));
        QVERIFY(f.session.isPending(positionA()));
    }

    /** ExplorerSession::refresh() asks the port for a position whose request is pending. */
    void TestExplorerSession::refreshAsksForPendingPosition() {
        Fixture f;
        f.session.explore(positionA());

        f.session.refresh(positionA());

        QCOMPARE(f.explorer.requests.size(), 2u);
        QCOMPARE(text(f.explorer.requests.back()), text(positionA()));
    }

    /**
     * A successful reply is stored, readable through ExplorerSession::result(), announced once by
     * ExplorerSession::resultReady(), and leaves its position no longer pending.
     */
    void TestExplorerSession::storesAndAnnouncesReply() {
        Fixture f;
        f.session.explore(positionA());

        f.explorer.reply(replyFor(positionA()));

        QVERIFY(f.session.result(positionA()) == replyFor(positionA()));
        QVERIFY(!f.session.isPending(positionA()));
        QCOMPARE(f.recorder.ready.size(), 1u);
        QVERIFY(f.recorder.ready.front() == replyFor(positionA()));
        QVERIFY(f.recorder.failed.empty());
    }

    /**
     * Replies for two positions, arriving in the opposite order to their requests, are both
     * stored and announced in the order they arrive.
     */
    void TestExplorerSession::storesRepliesArrivingOutOfOrder() {
        Fixture f;
        f.session.explore(positionA());
        f.session.explore(positionB());

        f.explorer.reply(replyFor(positionB()));
        f.explorer.reply(replyFor(positionA()));

        QVERIFY(f.session.result(positionA()) == replyFor(positionA()));
        QVERIFY(f.session.result(positionB()) == replyFor(positionB()));
        QCOMPARE(f.recorder.ready.size(), 2u);
        QCOMPARE(text(f.recorder.ready.front().key), text(positionB()));
        QCOMPARE(text(f.recorder.ready.back().key), text(positionA()));
    }

    /** A later successful reply for a position replaces its stored result. */
    void TestExplorerSession::laterReplyReplacesResult() {
        Fixture f;
        f.session.explore(positionA());
        f.explorer.reply(replyFor(positionA(), 100));
        f.session.refresh(positionA());

        f.explorer.reply(replyFor(positionA(), 120));

        QVERIFY(f.session.result(positionA()) == replyFor(positionA(), 120));
        QCOMPARE(f.recorder.ready.size(), 2u);
    }

    /** A reply for a position that was never asked for is stored and announced all the same. */
    void TestExplorerSession::storesUnrequestedReply() {
        Fixture f;

        f.explorer.reply(replyFor(positionB()));

        QVERIFY(f.session.result(positionB()) == replyFor(positionB()));
        QCOMPARE(f.recorder.ready.size(), 1u);
        QVERIFY(f.explorer.requests.empty());
    }

    /**
     * A failed refresh leaves its position no longer pending and its stored result in place, and
     * is announced once by ExplorerSession::failed() with its position and message.
     */
    void TestExplorerSession::failureKeepsStoredResult() {
        Fixture f;
        f.session.explore(positionA());
        f.explorer.reply(replyFor(positionA()));
        f.session.refresh(positionA());

        f.explorer.fail(positionA(), QStringLiteral("msg"));

        QVERIFY(!f.session.isPending(positionA()));
        QVERIFY(f.session.result(positionA()) == replyFor(positionA()));
        QCOMPARE(f.recorder.failed.size(), 1u);
        QCOMPARE(text(f.recorder.failed.front().first), text(positionA()));
        QCOMPARE(f.recorder.failed.front().second, QStringLiteral("msg"));
        QCOMPARE(f.recorder.ready.size(), 1u);
    }

    /**
     * After the only request for a position fails, the position has no result and is no longer
     * pending, so ExplorerSession::explore() asks for it again.
     */
    void TestExplorerSession::exploreAsksAgainAfterFailure() {
        Fixture f;
        f.session.explore(positionB());
        f.explorer.fail(positionB(), QStringLiteral("msg"));
        QVERIFY(!f.session.result(positionB()).has_value());

        f.session.explore(positionB());

        QCOMPARE(f.explorer.requests.size(), 2u);
        QCOMPARE(text(f.explorer.requests.back()), text(positionB()));
        QVERIFY(f.session.isPending(positionB()));
    }

    /**
     * A reply that the port emits before OpeningExplorer::explore() returns is stored and
     * announced, and leaves its position no longer pending: the session marks a position pending
     * before it asks.
     */
    void TestExplorerSession::storesReplyDeliveredDuringRequest() {
        Fixture f;
        f.explorer.immediateReply = replyFor(positionA());

        f.session.explore(positionA());

        QVERIFY(f.session.result(positionA()) == replyFor(positionA()));
        QVERIFY(!f.session.isPending(positionA()));
        QCOMPARE(f.recorder.ready.size(), 1u);
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestExplorerSession)
#include "test_explorer_session.moc"
