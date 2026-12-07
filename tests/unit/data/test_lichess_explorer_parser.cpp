/**
 * @file
 * Tests for data::LichessExplorerParser.
 */

#include "test_lichess_explorer_parser.h"

#include "explorer/lichess_explorer_parser.h"

using csrt::data::LichessExplorerParser;
using csrt::domain::FEN;
using csrt::domain::PositionStats;
using csrt::domain::UCIMove;

namespace {
    void compareStats(const PositionStats &actual, const PositionStats &expected) {
        QCOMPARE(actual.games, expected.games);
        QCOMPARE(actual.whiteWins, expected.whiteWins);
        QCOMPARE(actual.draws, expected.draws);
        QCOMPARE(actual.blackWins, expected.blackWins);
    }
} // namespace

namespace csrt::test {
    void TestLichessExplorerParser::parsesPositionAndMoves() {
        const QByteArray response = R"({
            "white": 40, "draws": 30, "black": 30,
            "moves": [
                {"uci": "e2e4", "san": "e4", "white": 25, "draws": 20, "black": 15},
                {"uci": "d2d4", "san": "d4", "white": 15, "draws": 10, "black": 15}
            ]
        })";

        const auto position =
            LichessExplorerParser::parseResponse(FEN::startingPosition(), response);

        QVERIFY(position.fen == FEN::startingPosition());
        compareStats(position.stats, PositionStats{100, 40, 30, 30});
        QCOMPARE(position.moves.size(), 2u);
        QVERIFY(position.moves[0].uci == UCIMove("e2e4"));
        compareStats(position.moves[0].stats, PositionStats{60, 25, 20, 15});
        QVERIFY(position.moves[1].uci == UCIMove("d2d4"));
        compareStats(position.moves[1].stats, PositionStats{40, 15, 10, 15});
    }

    // The starting position on Lichess has more white and black wins than an int holds.
    void TestLichessExplorerParser::countsAboveIntRange() {
        const QByteArray response = R"({
            "white": 2800000000, "draws": 229310553, "black": 2600000000,
            "moves": [
                {"uci": "e2e4", "san": "e4", "white": 2200000000, "draws": 100000000,
                 "black": 2147483648}
            ]
        })";

        const auto position =
            LichessExplorerParser::parseResponse(FEN::startingPosition(), response);

        compareStats(position.stats, PositionStats{5629310553, 2800000000, 229310553, 2600000000});
        QCOMPARE(position.moves.size(), 1u);
        compareStats(
            position.moves[0].stats,
            PositionStats{4447483648, 2200000000, 100000000, 2147483648});
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestLichessExplorerParser)
