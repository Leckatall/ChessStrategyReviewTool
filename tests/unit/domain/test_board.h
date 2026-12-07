/**
 * @file
 * Tests for domain::Board.
 */

#ifndef CHESSREPO_TEST_BOARD_H
#define CHESSREPO_TEST_BOARD_H

#include <QtTest/QtTest>

namespace csrt::test {
    /** Tests of domain::Board: legal targets, playing and undoing moves, and loading a FEN. */
    class TestBoard : public QObject {
        Q_OBJECT
    private slots:
        void startingPositionHas32Pieces();
        void legalTargetsFromE2();
        void noTargetsForOpponentPiece();
        void playAndUndoRestoresPosition();
        void setFenLoadsPosition();
        void setFenFailureKeepsPosition();
    };
} // namespace csrt::test

#endif //CHESSREPO_TEST_BOARD_H
