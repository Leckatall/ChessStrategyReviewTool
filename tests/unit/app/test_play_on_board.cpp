/**
 * @file
 * Tests for application::PlayOnBoard.
 */

#include "test_play_on_board.h"

#include <unordered_set>

#include "session/session.h"
#include "usecases/play_on_board.h"

using csrt::application::PlayOnBoard;
using csrt::application::Session;
using csrt::domain::Arrow;
using csrt::domain::Square;

namespace {
    const Square E2(5, 2);
    const Square E4(5, 4);
    const Square E5(5, 5);
    const Square G1(7, 1);
    const Square F3(6, 3);
    const Square H3(8, 3);
} // namespace

namespace csrt::test {
    void TestPlayOnBoard::piecesAtStart() {
        Session session;
        const PlayOnBoard useCase(session);

        QCOMPARE(useCase.pieces().size(), 32u);
    }

    void TestPlayOnBoard::legalTargetsAtStart() {
        Session session;
        const PlayOnBoard useCase(session);

        QVERIFY(useCase.legalTargetsFrom(G1) == (std::unordered_set<Square>{F3, H3}));
    }

    void TestPlayOnBoard::playLegalMove() {
        Session session;
        PlayOnBoard useCase(session);
        const QSignalSpy positionSpy(&useCase, &PlayOnBoard::positionChanged);

        QVERIFY(useCase.playMove(E2, E4));

        QCOMPARE(positionSpy.count(), 1);
    }

    void TestPlayOnBoard::rejectIllegalMove() {
        Session session;
        PlayOnBoard useCase(session);
        const QSignalSpy positionSpy(&useCase, &PlayOnBoard::positionChanged);
        const QSignalSpy arrowsSpy(&useCase, &PlayOnBoard::arrowsChanged);

        QVERIFY(!useCase.playMove(E2, E5));

        QCOMPARE(positionSpy.count(), 0);
        QCOMPARE(arrowsSpy.count(), 0);
    }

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

    void TestPlayOnBoard::drawArrowAddsArrow() {
        Session session;
        PlayOnBoard useCase(session);
        const QSignalSpy arrowsSpy(&useCase, &PlayOnBoard::arrowsChanged);

        QVERIFY(useCase.drawArrow({E2, E4}));

        QCOMPARE(arrowsSpy.count(), 1);
        QCOMPARE(useCase.arrows().size(), 1u);
        QVERIFY(useCase.arrows().front() == (Arrow{E2, E4}));
    }

    void TestPlayOnBoard::drawDuplicateArrowIgnored() {
        Session session;
        PlayOnBoard useCase(session);
        const QSignalSpy arrowsSpy(&useCase, &PlayOnBoard::arrowsChanged);

        QVERIFY(useCase.drawArrow({E2, E4}));
        QVERIFY(!useCase.drawArrow({E2, E4}));

        QCOMPARE(arrowsSpy.count(), 1);
        QCOMPARE(useCase.arrows().size(), 1u);
    }

    void TestPlayOnBoard::drawSameSquareArrowIgnored() {
        Session session;
        PlayOnBoard useCase(session);
        const QSignalSpy arrowsSpy(&useCase, &PlayOnBoard::arrowsChanged);

        QVERIFY(!useCase.drawArrow({E2, E2}));

        QCOMPARE(arrowsSpy.count(), 0);
        QVERIFY(useCase.arrows().empty());
    }

    // [docs: test-move-clears-arrows]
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

    void TestPlayOnBoard::moveWithoutArrowsEmitsNoArrowsChanged() {
        Session session;
        PlayOnBoard useCase(session);
        const QSignalSpy arrowsSpy(&useCase, &PlayOnBoard::arrowsChanged);

        QVERIFY(useCase.playMove(E2, E4));

        QCOMPARE(arrowsSpy.count(), 0);
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestPlayOnBoard)
