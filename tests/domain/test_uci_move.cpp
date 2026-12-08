/**
 * @file
 * Tests for domain::UCIMove.
 */

#include <functional>
#include <stdexcept>
#include <string>
#include <QtTest/QtTest>

#include "notation/square.h"
#include "notation/uci_move.h"

using csrt::domain::Square;
using csrt::domain::UCIMove;

namespace {
    /** Returns the hash the standard library gives @p move. */
    std::size_t hashOf(const UCIMove &move) {
        return std::hash<UCIMove>{}(move);
    }
} // namespace

namespace csrt::test {
    /**
     * Tests of domain::UCIMove: which texts it accepts, the text it keeps, its squares and
     * promotion piece, and its equality and hash.
     */
    class TestUciMove : public QObject {
        Q_OBJECT
    private slots:
        void valueIsTextGiven();
        void invalidTextThrows_data();
        void invalidTextThrows();
        void squaresAndPromotionRead();
        void equalMovesHashEqual();
    };

    /** value() returns exactly the text the move was created from. */
    void TestUciMove::valueIsTextGiven() {
        QCOMPARE(UCIMove("e7e8q").value(), std::string("e7e8q"));
    }

    /** Texts that break the UCI move format in one way each. */
    void TestUciMove::invalidTextThrows_data() {
        QTest::addColumn<QString>("text");

        QTest::newRow("empty") << "";
        QTest::newRow("one square") << "e2";
        QTest::newRow("rank off the board") << "e2e9";
        QTest::newRow("promotion to king") << "e7e8k";
        QTest::newRow("upper-case promotion") << "e7e8Q";
    }

    /** Creating a move from a malformed text throws std::invalid_argument. */
    void TestUciMove::invalidTextThrows() {
        QFETCH(QString, text);

        QVERIFY(!UCIMove::isValid(text.toStdString()));
        QVERIFY_THROWS_EXCEPTION(std::invalid_argument, UCIMove(text.toStdString()));
    }

    /**
     * from() and to() give the two squares as domain::Square, and promotion() the promotion
     * piece, or `'\0'` for a move that doesn't promote.
     */
    void TestUciMove::squaresAndPromotionRead() {
        const UCIMove push("e2e4");
        QVERIFY(push.from() == Square("e2"));
        QVERIFY(push.to() == Square("e4"));
        QCOMPARE(push.promotion(), '\0');

        const UCIMove promotion("e7e8q");
        QVERIFY(promotion.from() == Square("e7"));
        QVERIFY(promotion.to() == Square("e8"));
        QCOMPARE(promotion.promotion(), 'q');
    }

    /** Moves with the same text are equal and hash equal; moves with different texts differ. */
    void TestUciMove::equalMovesHashEqual() {
        QVERIFY(UCIMove("e2e4") == UCIMove("e2e4"));
        QCOMPARE(hashOf(UCIMove("e2e4")), hashOf(UCIMove("e2e4")));
        QVERIFY(UCIMove("e2e4") != UCIMove("d2d4"));
        QVERIFY(UCIMove("e7e8q") != UCIMove("e7e8n"));
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestUciMove)
#include "test_uci_move.moc"
