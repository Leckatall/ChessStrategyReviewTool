/**
 * @file
 * Tests for domain::PositionKey.
 */

#include <functional>
#include <QtTest/QtTest>

#include "notation/position_key.h"

using csrt::domain::FEN;
using csrt::domain::PositionKey;

namespace {
    /** Returns the key of the position @p fen, which must be a valid FEN. */
    PositionKey keyOf(const QString &fen) {
        return PositionKey(FEN(fen.toStdString()));
    }

    /** Returns the hash the standard library gives @p key. */
    std::size_t hashOf(const PositionKey &key) {
        return std::hash<PositionKey>{}(key);
    }
} // namespace

namespace csrt::test {
    /**
     * Tests of domain::PositionKey: which FEN fields decide whether two positions share a key.
     */
    class TestPositionKey : public QObject {
        Q_OBJECT
    private slots:
        void samePositionAtAnotherMoveNumberSharesKey();
        void differentPositionsHaveDifferentKeys_data();
        void differentPositionsHaveDifferentKeys();
    };

    /**
     * The starting position reached again after 1. Nf3 Nf6 2. Ng1 Ng8, with a half-move clock of
     * 4 and a move number of 3, has the starting position's key and hash.
     */
    void TestPositionKey::samePositionAtAnotherMoveNumberSharesKey() {
        const PositionKey start = keyOf("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
        const PositionKey again = keyOf("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 4 3");

        QVERIFY(start == again);
        QCOMPARE(hashOf(start), hashOf(again));
    }

    /**
     * Pairs of FENs that differ in exactly one of the fields a key keeps: piece placement, side
     * to move, castling rights or en passant square.
     */
    void TestPositionKey::differentPositionsHaveDifferentKeys_data() {
        QTest::addColumn<QString>("first");
        QTest::addColumn<QString>("second");

        QTest::newRow("piece placement")
            << "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"
            << "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR w KQkq - 0 1";
        QTest::newRow("side to move") << "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"
                                      << "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR b KQkq - 0 1";
        QTest::newRow("castling rights")
            << "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"
            << "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w Kkq - 0 1";
        QTest::newRow("en passant square")
            << "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1"
            << "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq - 0 1";
    }

    /** Two positions that differ in one of the fields a key keeps have different keys. */
    void TestPositionKey::differentPositionsHaveDifferentKeys() {
        QFETCH(QString, first);
        QFETCH(QString, second);

        QVERIFY(!(keyOf(first) == keyOf(second)));
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestPositionKey)
#include "test_position_key.moc"
