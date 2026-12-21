/**
 * @file
 * Tests for application::Session.
 */

#include <QtTest/QtTest>

#include "notation/arrow.h"
#include "notation/fen.h"
#include "notation/square.h"
#include "notation/uci_move.h"
#include "session/session.h"

using csrt::application::Session;
using csrt::domain::Arrow;
using csrt::domain::FEN;
using csrt::domain::Square;
using csrt::domain::UCIMove;

namespace {
    /** The FEN text of @p session's current position, for readable comparisons. */
    QString fenOf(const Session &session) {
        return QString::fromStdString(session.board().fen().value());
    }

    /** The FEN text of the standard starting position. */
    QString startingFen() {
        return QString::fromStdString(FEN::startingPosition().value());
    }
} // namespace

namespace csrt::test {
    /** Tests of application::Session's fresh navigation. Each case builds a real Session. */
    class TestSession : public QObject {
        Q_OBJECT
    private slots:
        void freshNavigationIsCallable();
        void freshNavigationResetsBoard();
        void freshNavigationAnnouncesAtStart();
        void freshNavigationClearsArrowsFirst();
    };

    /** `startFreshNavigation()` on a session at the starting position leaves it there. */
    void TestSession::freshNavigationIsCallable() {
        Session session;

        session.startFreshNavigation();

        QCOMPARE(fenOf(session), startingFen());
    }

    /**
     * After 1. e4 e5, `startFreshNavigation()` returns the board to the starting position with no
     * move history, so there is nothing left to undo.
     */
    void TestSession::freshNavigationResetsBoard() {
        Session session;
        QVERIFY(session.playMove(UCIMove{"e2e4"}));
        QVERIFY(session.playMove(UCIMove{"e7e5"}));

        session.startFreshNavigation();

        QCOMPARE(session.board().history().size(), 0u);
        QCOMPARE(fenOf(session), startingFen());
        QVERIFY(!session.undoMove());
    }

    /**
     * `startFreshNavigation()` on a new session, with nothing to reset, emits
     * `Session::positionChanged()` once and no `Session::arrowsChanged()`.
     */
    void TestSession::freshNavigationAnnouncesAtStart() {
        Session session;
        const QSignalSpy positionSpy(&session, &Session::positionChanged);
        const QSignalSpy arrowsSpy(&session, &Session::arrowsChanged);

        session.startFreshNavigation();

        QCOMPARE(positionSpy.count(), 1);
        QCOMPARE(arrowsSpy.count(), 0);
    }

    /**
     * `startFreshNavigation()` clears the arrows before `Session::positionChanged()` is emitted,
     * then emits `Session::arrowsChanged()` once. The session has 1. e4 played and an arrow from
     * e7 to e5; the test reads the arrows inside the `Session::positionChanged()` handler.
     */
    void TestSession::freshNavigationClearsArrowsFirst() {
        Session session;
        QVERIFY(session.playMove(UCIMove{"e2e4"}));
        QVERIFY(session.addArrow(Arrow{Square{"e7"}, Square{"e5"}}));
        int positionCalls = 0;
        std::size_t arrowsSeenOnPositionChanged = 1;
        QStringList signalOrder;
        QObject::connect(&session, &Session::positionChanged, &session, [&] {
            ++positionCalls;
            arrowsSeenOnPositionChanged = session.arrows().size();
            signalOrder << QStringLiteral("positionChanged");
        });
        QObject::connect(&session, &Session::arrowsChanged, &session, [&] {
            signalOrder << QStringLiteral("arrowsChanged");
        });

        session.startFreshNavigation();

        QCOMPARE(positionCalls, 1);
        QCOMPARE(arrowsSeenOnPositionChanged, 0u);
        QCOMPARE(
            signalOrder,
            (QStringList{QStringLiteral("positionChanged"), QStringLiteral("arrowsChanged")}));
        QVERIFY(session.arrows().empty());
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestSession)
#include "test_session.moc"
