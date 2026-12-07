/**
 * @file
 * Tests for application::PlayOnBoard.
 */

#include <initializer_list>
#include <unordered_set>
#include <QtTest/QtTest>

#include "session/session.h"
#include "support/squares.h"
#include "usecases/play_on_board.h"

using csrt::application::PlayOnBoard;
using csrt::application::Session;
using csrt::domain::Arrow;
using csrt::domain::PieceType;
using csrt::domain::Square;
using csrt::domain::UCIMove;

namespace {
    /** Plays each of @p moves, in UCI, on @p session, checking that every one is played. */
    void playAll(Session &session, std::initializer_list<const char *> moves) {
        for (const char *move : moves) {
            QVERIFY2(session.playMove(UCIMove(move)), move);
        }
    }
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
        void castleByRookSquare();
        void promoteToQueen();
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
     * Moving the king onto its own rook's square, the target the board shows for castling,
     * castles: after 1. e4 e5 2. Nf3 Nc6 3. Bc4 Nf6, e1 to h1 leaves the king on g1 and the rook
     * on f1.
     */
    void TestPlayOnBoard::castleByRookSquare() {
        Session session;
        PlayOnBoard useCase(session);
        playAll(session, {"e2e4", "e7e5", "g1f3", "b8c6", "f1c4", "g8f6"});

        QVERIFY(useCase.playMove(E1, H1));

        QCOMPARE(session.board().pieceAt(G1), PieceType::WhiteKing);
        QCOMPARE(session.board().pieceAt(F1), PieceType::WhiteRook);
        QCOMPARE(session.board().pieceAt(H1), PieceType::None);
    }

    /**
     * A pawn moved to the last rank becomes a queen: the white pawn that reaches h7 captures the
     * knight on g8 and is a queen there.
     */
    void TestPlayOnBoard::promoteToQueen() {
        Session session;
        PlayOnBoard useCase(session);
        playAll(session, {"h2h4", "g7g5", "h4g5", "h7h6", "g5h6", "a7a6", "h6h7", "a6a5"});

        QVERIFY(useCase.playMove(H7, G8));

        QCOMPARE(session.board().pieceAt(G8), PieceType::WhiteQueen);
        QCOMPARE(session.board().pieceAt(H7), PieceType::None);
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
