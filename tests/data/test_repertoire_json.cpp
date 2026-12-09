/**
 * @file
 * Tests for data::RepertoireJson on repertoires and documents written in the test.
 */

#include <initializer_list>
#include <optional>
#include <vector>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStringList>
#include <QtTest/QTest>

#include "explorer/move_data.h"
#include "explorer/position_moves.h"
#include "explorer/position_stats.h"
#include "notation/colour.h"
#include "notation/position_key.h"
#include "notation/uci_move.h"
#include "repertoire/repertoire.h"
#include "repertoire/repertoire_json.h"

using csrt::application::RepertoireError;
using csrt::data::RepertoireJson;
using csrt::domain::Colour;
using csrt::domain::MoveData;
using csrt::domain::PositionKey;
using csrt::domain::PositionMoves;
using csrt::domain::PositionStats;
using csrt::domain::Repertoire;
using csrt::domain::UCIMove;

namespace {
    /// The key after 1.d4, as a file holds it.
    constexpr auto AFTER_D4 = "rnbqkbnr/pppppppp/8/8/3P4/8/PPP1PPPP/RNBQKBNR b KQkq -";

    /** Returns the object in the JSON text @p json. */
    QJsonObject parse(const char *json) {
        return QJsonDocument::fromJson(json).object();
    }

    /** Returns the array in the JSON text @p json. */
    QJsonArray parseArray(const char *json) {
        return QJsonDocument::fromJson(json).array();
    }

    /** Returns results with @p whiteWins, @p draws and @p blackWins, and their sum as games. */
    PositionStats results(std::int64_t whiteWins, std::int64_t draws, std::int64_t blackWins) {
        return PositionStats{whiteWins + draws + blackWins, whiteWins, draws, blackWins};
    }

    /** Returns the key of the position after playing @p moves from the root of @p repertoire. */
    PositionKey keyAfter(Repertoire &repertoire, std::initializer_list<const char *> moves) {
        PositionKey key = repertoire.graph.root();
        for (const auto *move : moves)
            key = *repertoire.graph.addMove(key, UCIMove(move));
        return key;
    }

    /** Returns a repertoire for @p colour holding each line in @p lines, added in order. */
    Repertoire withLines(
        Colour colour,
        std::initializer_list<std::initializer_list<const char *>> lines) {
        Repertoire repertoire{colour, {}};
        for (const auto &line : lines)
            keyAfter(repertoire, line);
        return repertoire;
    }

    /**
     * Returns a White document whose only line is 1.e4, with @p positions in place of its
     * `"positions"` array when one is given.
     */
    QJsonObject e4Document(const char *positions = nullptr) {
        auto document = parse(R"({
            "format": "csrt-repertoire",
            "version": {"major": 1, "minor": 0},
            "colour": "white",
            "positions": [
                {
                    "key": "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq -",
                    "moves": [
                        {
                            "uci": "e2e4",
                            "target": "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq -"
                        }
                    ]
                },
                {"key": "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq -", "moves": []}
            ]
        })");
        if (positions)
            document["positions"] = parseArray(positions);
        return document;
    }

    /** Returns the kind of error @p result holds, or no value if it holds a repertoire. */
    template<typename Result>
    std::optional<RepertoireError::Kind> errorKind(const Result &result) {
        if (result)
            return std::nullopt;
        return result.error().kind;
    }
} // namespace

namespace csrt::test {
    /** Tests of data::RepertoireJson: the document it writes and how it reads one. */
    class TestRepertoireJson : public QObject {
        Q_OBJECT
    private slots:
        void writesFormatPageExample();
        void writesPositionsBreadthFirst();
        void omitsAbsentSnapshot();
        void roundTripsEmptyRepertoire();
        void roundTripsTranspositionsAndCycles();
        void roundTripsSnapshots();
        void rejectsWrongFormat();
        void rejectsOtherMajors();
        void readsNewerMinorAndIgnoresUnknownKeys();
        void rejectsBadColour();
        void rejectsIllegalOrMalformedMove();
        void rejectsTargetMismatch();
        void rejectsMissingRecords();
        void ignoresUnreachableRecords();
        void rejectsBadCounts();
    };

    /**
     * The 1.e4 White repertoire with a snapshot on the root gives the document of the example on
     * the Repertoire file format page, key for key.
     */
    void TestRepertoireJson::writesFormatPageExample() {
        Repertoire repertoire = withLines(Colour::White, {{"e2e4"}});
        QVERIFY(repertoire.graph.setExplorerData(
            PositionMoves{
                repertoire.graph.root(),
                results(1000, 900, 800),
                {MoveData(UCIMove("e2e4"), results(450, 380, 370)),
                 MoveData(UCIMove("d2d4"), results(300, 280, 250))}}));

        const auto expected = parse(R"({
            "format": "csrt-repertoire",
            "version": {"major": 1, "minor": 0},
            "colour": "white",
            "positions": [
                {
                    "key": "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq -",
                    "moves": [
                        {
                            "uci": "e2e4",
                            "target": "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq -"
                        }
                    ],
                    "snapshot": {
                        "results": {"whiteWins": 1000, "draws": 900, "blackWins": 800},
                        "moves": [
                            {
                                "uci": "e2e4",
                                "results": {"whiteWins": 450, "draws": 380, "blackWins": 370}
                            },
                            {
                                "uci": "d2d4",
                                "results": {"whiteWins": 300, "draws": 280, "blackWins": 250}
                            }
                        ]
                    }
                },
                {"key": "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq -", "moves": []}
            ]
        })");
        QVERIFY(!expected.isEmpty());
        QCOMPARE(RepertoireJson::toJson(repertoire), expected);
    }

    /**
     * Position records follow PositionGraph::positions(), breadth-first from the root, and each
     * record's moves keep the order they were added in.
     */
    void TestRepertoireJson::writesPositionsBreadthFirst() {
        Repertoire repertoire = withLines(Colour::White, {{"e2e4", "e7e5"}, {"d2d4"}});
        const auto positions = RepertoireJson::toJson(repertoire).value("positions").toArray();

        QStringList keys;
        for (const auto &record : positions)
            keys.append(record.toObject().value("key").toString());
        QStringList expected;
        for (const auto &key : repertoire.graph.positions())
            expected.append(QString::fromStdString(key.value()));
        QCOMPARE(keys, expected);

        const auto rootMoves = positions.at(0).toObject().value("moves").toArray();
        QCOMPARE(rootMoves.size(), 2);
        QCOMPARE(rootMoves.at(0).toObject().value("uci").toString(), QString("e2e4"));
        QCOMPARE(rootMoves.at(1).toObject().value("uci").toString(), QString("d2d4"));
    }

    /**
     * A position without a snapshot has no `"snapshot"` key, while a snapshot of a position with
     * no games is written with zero counts.
     */
    void TestRepertoireJson::omitsAbsentSnapshot() {
        Repertoire repertoire = withLines(Colour::White, {{"e2e4"}});
        QVERIFY(repertoire.graph.setExplorerData(
            PositionMoves{repertoire.graph.root(), PositionStats{}, {}}));
        const auto positions = RepertoireJson::toJson(repertoire).value("positions").toArray();

        const auto rootSnapshot = positions.at(0).toObject().value("snapshot").toObject();
        QCOMPARE(
            rootSnapshot.value("results").toObject(),
            parse(R"({"whiteWins": 0, "draws": 0, "blackWins": 0})"));
        QCOMPARE(rootSnapshot.value("moves").toArray(), QJsonArray());
        QVERIFY(!positions.at(1).toObject().contains("snapshot"));
    }

    /** An empty White and an empty Black repertoire read back equal, from a current version. */
    void TestRepertoireJson::roundTripsEmptyRepertoire() {
        for (const auto colour : {Colour::White, Colour::Black}) {
            const Repertoire repertoire{colour, {}};
            const auto read = RepertoireJson::fromJson(RepertoireJson::toJson(repertoire));
            QVERIFY(read);
            QCOMPARE(read->repertoire, repertoire);
            QVERIFY(!read->newerFormat);
        }
    }

    /** Transpositions and a line back to the root read back with the same moves in order. */
    void TestRepertoireJson::roundTripsTranspositionsAndCycles() {
        const Repertoire repertoire = withLines(
            Colour::Black,
            {{"d2d4", "g8f6", "c2c4", "e7e6"},
             {"c2c4", "e7e6", "d2d4", "g8f6"},
             {"g1f3", "g8f6", "f3g1", "f6g8"}});
        const auto read = RepertoireJson::fromJson(RepertoireJson::toJson(repertoire));
        QVERIFY(read);
        QCOMPARE(read->repertoire, repertoire);
    }

    /**
     * Snapshots on the root and on an inner position read back equal, keeping the explorer's move
     * order, with each games total computed as the sum of the three counts.
     */
    void TestRepertoireJson::roundTripsSnapshots() {
        Repertoire repertoire = withLines(Colour::White, {{"e2e4", "e7e5"}});
        const auto inner = keyAfter(repertoire, {"e2e4"});
        QVERIFY(repertoire.graph.setExplorerData(
            PositionMoves{
                repertoire.graph.root(),
                results(1000, 900, 800),
                {MoveData(UCIMove("d2d4"), results(300, 280, 250)),
                 MoveData(UCIMove("e2e4"), results(450, 380, 370))}}));
        QVERIFY(repertoire.graph.setExplorerData(PositionMoves{inner, PositionStats{}, {}}));

        const auto read = RepertoireJson::fromJson(RepertoireJson::toJson(repertoire));
        QVERIFY(read);
        QCOMPARE(read->repertoire, repertoire);
        const auto &rootSnapshot = read->repertoire.graph.node(repertoire.graph.root())->explorer;
        QVERIFY(rootSnapshot);
        QCOMPARE(rootSnapshot->stats.games, std::int64_t{2700});
        QCOMPARE(rootSnapshot->moves.front().stats.games, std::int64_t{830});
    }

    /** A document with no `"format"` or another `"format"` is not a repertoire. */
    void TestRepertoireJson::rejectsWrongFormat() {
        auto document = e4Document();
        document.remove("format");
        QCOMPARE(
            errorKind(RepertoireJson::fromJson(document)),
            RepertoireError::Kind::NotARepertoire);

        document["format"] = "csrt-settings";
        const auto result = RepertoireJson::fromJson(document);
        QCOMPARE(errorKind(result), RepertoireError::Kind::NotARepertoire);
        QVERIFY(!result.error().detail.isEmpty());
    }

    /**
     * Majors other than the current one are unsupported, while a missing or non-integer version
     * makes the document invalid.
     */
    void TestRepertoireJson::rejectsOtherMajors() {
        auto document = e4Document();
        for (const int major : {0, 2}) {
            document["version"] = QJsonObject{{"major", major}, {"minor", 0}};
            QCOMPARE(
                errorKind(RepertoireJson::fromJson(document)),
                RepertoireError::Kind::UnsupportedVersion);
        }

        document.remove("version");
        QCOMPARE(errorKind(RepertoireJson::fromJson(document)), RepertoireError::Kind::Invalid);
        document["version"] = parse(R"({"major": 1.5, "minor": 0})");
        QCOMPARE(errorKind(RepertoireJson::fromJson(document)), RepertoireError::Kind::Invalid);
        document["version"] = parse(R"({"major": "1", "minor": 0})");
        QCOMPARE(errorKind(RepertoireJson::fromJson(document)), RepertoireError::Kind::Invalid);
    }

    /**
     * A newer minor version reads, marked as newer, and unknown keys at every level are ignored
     * whatever the version.
     */
    void TestRepertoireJson::readsNewerMinorAndIgnoresUnknownKeys() {
        auto document = e4Document(R"([
            {
                "key": "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq -",
                "comment": "unknown",
                "moves": [
                    {
                        "uci": "e2e4",
                        "target": "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq -",
                        "weight": 3
                    }
                ],
                "snapshot": {
                    "results": {"whiteWins": 1, "draws": 2, "blackWins": 3, "rating": 2000},
                    "moves": [],
                    "openingName": "unknown"
                }
            },
            {"key": "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq -", "moves": []}
        ])");
        document["tags"] = QJsonArray{"unknown"};
        document["version"] = QJsonObject{{"major", 1}, {"minor", 3}};

        Repertoire expected = withLines(Colour::White, {{"e2e4"}});
        QVERIFY(expected.graph.setExplorerData(
            PositionMoves{expected.graph.root(), results(1, 2, 3), {}}));

        const auto newer = RepertoireJson::fromJson(document);
        QVERIFY(newer);
        QVERIFY(newer->newerFormat);
        QCOMPARE(newer->repertoire, expected);

        document["version"] = QJsonObject{{"major", 1}, {"minor", 0}};
        const auto current = RepertoireJson::fromJson(document);
        QVERIFY(current);
        QVERIFY(!current->newerFormat);
        QCOMPARE(current->repertoire, expected);
    }

    /** A colour other than white or black, or none, makes the document invalid. */
    void TestRepertoireJson::rejectsBadColour() {
        auto document = e4Document();
        document["colour"] = "green";
        QCOMPARE(errorKind(RepertoireJson::fromJson(document)), RepertoireError::Kind::Invalid);
        document.remove("colour");
        QCOMPARE(errorKind(RepertoireJson::fromJson(document)), RepertoireError::Kind::Invalid);
    }

    /** An illegal move and malformed move text make the document invalid without throwing. */
    void TestRepertoireJson::rejectsIllegalOrMalformedMove() {
        for (const auto *uci : {"e2e5", "zz99"}) {
            auto document = e4Document();
            auto positions = document["positions"].toArray();
            auto root = positions.at(0).toObject();
            auto moves = root["moves"].toArray();
            auto move = moves.at(0).toObject();
            move["uci"] = uci;
            moves[0] = move;
            root["moves"] = moves;
            positions[0] = root;
            document["positions"] = positions;
            QCOMPARE(errorKind(RepertoireJson::fromJson(document)), RepertoireError::Kind::Invalid);
        }
    }

    /** A move whose declared target differs from the position it reaches is invalid. */
    void TestRepertoireJson::rejectsTargetMismatch() {
        const auto document = e4Document(R"([
            {
                "key": "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq -",
                "moves": [
                    {
                        "uci": "e2e4",
                        "target": "rnbqkbnr/pppppppp/8/8/3P4/8/PPP1PPPP/RNBQKBNR b KQkq -"
                    }
                ]
            },
            {"key": "rnbqkbnr/pppppppp/8/8/3P4/8/PPP1PPPP/RNBQKBNR b KQkq -", "moves": []}
        ])");
        QCOMPARE(errorKind(RepertoireJson::fromJson(document)), RepertoireError::Kind::Invalid);
    }

    /** A document without the root's record, or without a reached position's, is invalid. */
    void TestRepertoireJson::rejectsMissingRecords() {
        const auto noRoot = e4Document(R"([
            {"key": "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq -", "moves": []}
        ])");
        QCOMPARE(errorKind(RepertoireJson::fromJson(noRoot)), RepertoireError::Kind::Invalid);

        const auto noTarget = e4Document(R"([
            {
                "key": "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq -",
                "moves": [
                    {
                        "uci": "e2e4",
                        "target": "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq -"
                    }
                ]
            }
        ])");
        QCOMPARE(errorKind(RepertoireJson::fromJson(noTarget)), RepertoireError::Kind::Invalid);
    }

    /** A well-formed record that no recorded move reaches is dropped. */
    void TestRepertoireJson::ignoresUnreachableRecords() {
        auto document = e4Document();
        auto positions = document["positions"].toArray();
        positions.append(QJsonObject{{"key", AFTER_D4}, {"moves", QJsonArray()}});
        document["positions"] = positions;

        const auto read = RepertoireJson::fromJson(document);
        QVERIFY(read);
        QCOMPARE(read->repertoire, withLines(Colour::White, {{"e2e4"}}));
    }

    /** A negative, fractional or text count in a snapshot makes the document invalid. */
    void TestRepertoireJson::rejectsBadCounts() {
        for (const QJsonValue &count : {QJsonValue(-1), QJsonValue(1.5), QJsonValue("10")}) {
            auto document = e4Document();
            auto positions = document["positions"].toArray();
            auto root = positions.at(0).toObject();
            root["snapshot"] = QJsonObject{
                {"results", QJsonObject{{"whiteWins", count}, {"draws", 0}, {"blackWins", 0}}},
                {"moves", QJsonArray()}};
            positions[0] = root;
            document["positions"] = positions;
            QCOMPARE(errorKind(RepertoireJson::fromJson(document)), RepertoireError::Kind::Invalid);
        }
    }
} // namespace csrt::test

QTEST_APPLESS_MAIN(csrt::test::TestRepertoireJson)
#include "test_repertoire_json.moc"
