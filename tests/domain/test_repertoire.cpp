/**
 * @file
 * Tests the colour and graph that a Repertoire holds as one value.
 */

#include <QtTest/QTest>

#include "notation/colour.h"
#include "notation/uci_move.h"
#include "repertoire/position_graph.h"
#include "repertoire/repertoire.h"

using csrt::domain::Colour;
using csrt::domain::PositionGraph;
using csrt::domain::Repertoire;
using csrt::domain::UCIMove;

namespace csrt::test {
    /** Tests that Repertoire behaves as a value made of its colour and its graph. */
    class TestRepertoire : public QObject {
        Q_OBJECT
    private slots:
        void defaultIsEmptyWhiteRepertoire();
        void equalityComparesColourAndGraph();
        void copiesAreIndependent();
    };

    /** A default repertoire is for White and holds a new graph, containing only the root. */
    void TestRepertoire::defaultIsEmptyWhiteRepertoire() {
        const Repertoire repertoire;
        QCOMPARE(repertoire.colour, Colour::White);
        QCOMPARE(repertoire.graph, PositionGraph());
    }

    /** Repertoires are equal only when both their colours and their graphs are equal. */
    void TestRepertoire::equalityComparesColourAndGraph() {
        const Repertoire white;
        QCOMPARE(Repertoire(), white);

        Repertoire black;
        black.colour = Colour::Black;
        QVERIFY(black != white);

        Repertoire withMove;
        QVERIFY(withMove.graph.addMove(withMove.graph.root(), UCIMove("e2e4")));
        QVERIFY(withMove != white);
    }

    /** Adding a move to a copy's graph leaves the original repertoire unchanged. */
    void TestRepertoire::copiesAreIndependent() {
        const Repertoire original;
        Repertoire copy = original;
        QVERIFY(copy.graph.addMove(copy.graph.root(), UCIMove("e2e4")));
        QCOMPARE(original, Repertoire());
        QVERIFY(copy != original);
    }
} // namespace csrt::test

QTEST_APPLESS_MAIN(csrt::test::TestRepertoire)
#include "test_repertoire.moc"
