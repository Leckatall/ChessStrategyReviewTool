/**
 * @file
 * Tests for application::PlayOnBoard.
 */

#include <unordered_set>
#include <QtTest/QtTest>

#include "session/session.h"
#include "usecases/play_on_board.h"

using csrt::application::PlayOnBoard;
using csrt::application::Session;
using csrt::domain::Arrow;
using csrt::domain::Square;

namespace {
    /// The e2 square.
    const Square E2(5, 2);
    /// The e4 square.
    const Square E4(5, 4);
    /// The e5 square.
    const Square E5(5, 5);
    /// The g1 square.
    const Square G1(7, 1);
    /// The f3 square.
    const Square F3(6, 3);
    /// The h3 square.
    const Square H3(8, 3);
} // namespace

namespace csrt::test {
    /**
     * Tests of application::PlayOnBoard: moves, undo and arrows, and the signals they emit. Each
     * case builds the use case on a real application::Session.
     */
    class TestPlayOnBoard : public QObject {
        Q_OBJECT
    private slots:
        void piecesAtStart();
        void legalTargetsAtStart();
        void playLegalMove();
        void rejectIllegalMove();
        void undoAfterMove();
        void drawArrowAddsArrow();
        void drawDuplicateArrowIgnored();
        void drawSameSquareArrowIgnored();
        void moveClearsArrows();
        void moveWithoutArrowsEmitsNoArrowsChanged();
    };

    /** The starting position has 32 pieces. */
    void TestPlayOnBoard::piecesAtStart() {
        Session session;
        const PlayOnBoard useCase(session);

        QCOMPARE(useCase.pieces().size(), 32u);
    }

    /** The knight on g1 can move to f3 and h3, and nowhere else. */
    void TestPlayOnBoard::legalTargetsAtStart() {
        Session session;
        const PlayOnBoard useCase(session);

        QVERIFY(useCase.legalTargetsFrom(G1) == (std::unordered_set<Square>{F3, H3}));
    }

    /** A legal move, e2 to e4, is played and emits PlayOnBoard::positionChanged() once. */
    void TestPlayOnBoard::playLegalMove() {
        Session session;
        PlayOnBoard useCase(session);
        const QSignalSpy positionSpy(&useCase, &PlayOnBoard::positionChanged);

        QVERIFY(useCase.playMove(E2, E4));

        QCOMPARE(positionSpy.count(), 1);
    }

    /** An illegal move, e2 to e5, is refused and emits neither signal. */
    void TestPlayOnBoard::rejectIllegalMove() {
        Session session;
        PlayOnBoard useCase(session);
        const QSignalSpy positionSpy(&useCase, &PlayOnBoard::positionChanged);
        const QSignalSpy arrowsSpy(&useCase, &PlayOnBoard::arrowsChanged);

        QVERIFY(!useCase.playMove(E2, E5));

        QCOMPARE(positionSpy.count(), 0);
        QCOMPARE(arrowsSpy.count(), 0);
    }

    /**
     * Undoing a move emits PlayOnBoard::positionChanged() once. With nothing left to undo, undo
     * returns false and emits nothing.
     */
    void TestPlayOnBoard::undoAfterMove() {
        Session session;
        PlayOnBoard useCase(session);
        QVERIFY(useCase.playMove(E2, E4));
        const QSignalSpy positionSpy(&useCase, &PlayOnBoard::positionChanged);

        QVERIFY(useCase.undoMove());
        QCOMPARE(positionSpy.count(), 1);

        QVERIFY(!useCase.undoMove());
        QCOMPARE(positionSpy.count(), 1);
    }

    /** Drawing an arrow adds it and emits PlayOnBoard::arrowsChanged() once. */
    void TestPlayOnBoard::drawArrowAddsArrow() {
        Session session;
        PlayOnBoard useCase(session);
        const QSignalSpy arrowsSpy(&useCase, &PlayOnBoard::arrowsChanged);

        QVERIFY(useCase.drawArrow({E2, E4}));

        QCOMPARE(arrowsSpy.count(), 1);
        QCOMPARE(useCase.arrows().size(), 1u);
        QVERIFY(useCase.arrows().front() == (Arrow{E2, E4}));
    }

    /** Drawing the same arrow again is refused and emits nothing, leaving one arrow. */
    void TestPlayOnBoard::drawDuplicateArrowIgnored() {
        Session session;
        PlayOnBoard useCase(session);
        const QSignalSpy arrowsSpy(&useCase, &PlayOnBoard::arrowsChanged);

        QVERIFY(useCase.drawArrow({E2, E4}));
        QVERIFY(!useCase.drawArrow({E2, E4}));

        QCOMPARE(arrowsSpy.count(), 1);
        QCOMPARE(useCase.arrows().size(), 1u);
    }

    /** An arrow from a square to itself is refused and emits nothing. */
    void TestPlayOnBoard::drawSameSquareArrowIgnored() {
        Session session;
        PlayOnBoard useCase(session);
        const QSignalSpy arrowsSpy(&useCase, &PlayOnBoard::arrowsChanged);

        QVERIFY(!useCase.drawArrow({E2, E2}));

        QCOMPARE(arrowsSpy.count(), 0);
        QVERIFY(useCase.arrows().empty());
    }

    // [docs: test-move-clears-arrows]
    /**
     * A move clears the arrows before PlayOnBoard::positionChanged() is emitted, and emits
     * PlayOnBoard::arrowsChanged() once. The test reads the arrows inside the
     * PlayOnBoard::positionChanged() handler.
     */
    void TestPlayOnBoard::moveClearsArrows() {
        Session session;
        PlayOnBoard useCase(session);
        QVERIFY(useCase.drawArrow({E2, E4}));
        const QSignalSpy arrowsSpy(&useCase, &PlayOnBoard::arrowsChanged);
        std::size_t arrowsSeenOnPositionChanged = 1;
        QObject::connect(&useCase, &PlayOnBoard::positionChanged, &useCase, [&] {
            arrowsSeenOnPositionChanged = useCase.arrows().size();
        });

        QVERIFY(useCase.playMove(E2, E4));

        QVERIFY(useCase.arrows().empty());
        QCOMPARE(arrowsSpy.count(), 1);
        QCOMPARE(arrowsSeenOnPositionChanged, 0u);
    }
    // [/docs: test-move-clears-arrows]

    /** A move with no arrows drawn emits no PlayOnBoard::arrowsChanged(). */
    void TestPlayOnBoard::moveWithoutArrowsEmitsNoArrowsChanged() {
        Session session;
        PlayOnBoard useCase(session);
        const QSignalSpy arrowsSpy(&useCase, &PlayOnBoard::arrowsChanged);

        QVERIFY(useCase.playMove(E2, E4));

        QCOMPARE(arrowsSpy.count(), 0);
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestPlayOnBoard)
#include "test_play_on_board.moc"
