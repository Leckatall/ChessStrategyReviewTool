/**
 * @file
 * Tests for data::LichessExplorerParser.
 */

#ifndef CHESSREPO_TEST_LICHESS_EXPLORER_PARSER_H
#define CHESSREPO_TEST_LICHESS_EXPLORER_PARSER_H

#include <QtTest/QtTest>

namespace csrt::test {
    /** Tests of data::LichessExplorerParser on explorer responses written in the test. */
    class TestLichessExplorerParser : public QObject {
        Q_OBJECT
    private slots:
        void parsesPositionAndMoves();
        void countsAboveIntRange();
    };
} // namespace csrt::test

#endif //CHESSREPO_TEST_LICHESS_EXPLORER_PARSER_H
