/**
 * @file
 * Tests for domain::FEN.
 */

#include <stdexcept>
#include <string>
#include <QtTest/QtTest>

#include "notation/fen.h"

using csrt::domain::FEN;

namespace {
    /// The standard starting position, written out.
    constexpr const char *STARTING_TEXT =
        "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

    /// The position after 1. e4 c5: White to move, with an en passant square, at move 2.
    constexpr const char *SICILIAN_TEXT =
        "rnbqkbnr/pp1ppppp/8/2p5/4P3/8/PPPP1PPP/RNBQKBNR w KQkq c6 0 2";
} // namespace

namespace csrt::test {
    /**
     * Tests of domain::FEN: which texts it accepts, the text it keeps, its fields and its
     * equality.
     */
    class TestFen : public QObject {
        Q_OBJECT
    private slots:
        void valueIsTextGiven();
        void invalidTextThrows_data();
        void invalidTextThrows();
        void namedPositionsHaveStandardText();
        void equalOnlyWhenTextIs();
        void fieldsReadFromText();
    };

    /** value() returns exactly the text the FEN was created from. */
    void TestFen::valueIsTextGiven() {
        const FEN fen(SICILIAN_TEXT);

        QCOMPARE(fen.value(), std::string(SICILIAN_TEXT));
    }

    /** Texts that break the FEN format in one way each. */
    void TestFen::invalidTextThrows_data() {
        QTest::addColumn<QString>("text");

        QTest::newRow("empty") << "";
        QTest::newRow("seven ranks") << "rnbqkbnr/pppppppp/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
        QTest::newRow("no move number") << "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0";
        QTest::newRow("bad side to move")
            << "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR x KQkq - 0 1";
        QTest::newRow("bad en passant square")
            << "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq e4 0 1";
    }

    /** Creating a FEN from a malformed text throws std::invalid_argument. */
    void TestFen::invalidTextThrows() {
        QFETCH(QString, text);

        QVERIFY(!FEN::isValid(text.toStdString()));
        QVERIFY_THROWS_EXCEPTION(std::invalid_argument, FEN(text.toStdString()));
    }

    /** startingPosition() and emptyBoard() give the standard texts for those positions. */
    void TestFen::namedPositionsHaveStandardText() {
        QCOMPARE(FEN::startingPosition().value(), std::string(STARTING_TEXT));
        QCOMPARE(FEN::emptyBoard().value(), std::string("8/8/8/8/8/8/8/8 w - - 0 1"));
    }

    /**
     * Two FENs are equal when their texts are. The starting position with another move number is
     * a different FEN.
     */
    void TestFen::equalOnlyWhenTextIs() {
        QVERIFY(FEN(STARTING_TEXT) == FEN::startingPosition());
        QVERIFY(
            FEN("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 2") !=
            FEN::startingPosition());
    }

    /** Each field accessor reads its own field of the text. */
    void TestFen::fieldsReadFromText() {
        const FEN fen(SICILIAN_TEXT);

        QCOMPARE(fen.boardState(), std::string("rnbqkbnr/pp1ppppp/8/2p5/4P3/8/PPPP1PPP/RNBQKBNR"));
        QCOMPARE(fen.activeColor(), std::string("w"));
        QCOMPARE(fen.castlingRights(), std::string("KQkq"));
        QCOMPARE(fen.enPassantTarget(), std::string("c6"));
        QCOMPARE(fen.halfmoveClock(), 0);
        QCOMPARE(fen.fullmoveNumber(), 2);
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestFen)
#include "test_fen.moc"
