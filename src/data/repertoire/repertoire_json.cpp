#include "repertoire_json.h"

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <unordered_set>
#include <utility>
#include <vector>
#include <QHash>
#include <QJsonArray>
#include <QJsonValue>
#include <QString>

#include "explorer/position_moves.h"
#include "explorer/position_stats.h"
#include "notation/colour.h"
#include "notation/position_key.h"
#include "notation/uci_move.h"
#include "repertoire/position_graph.h"

namespace csrt::data {
    namespace {
        /// Position records by key, as the file holds them.
        using Records = QHash<QString, QJsonObject>;

        /// The value of `"format"` in every repertoire document.
        constexpr auto FORMAT_NAME = "csrt-repertoire";

        /** Returns an error of @p kind explained by @p detail. */
        std::unexpected<application::RepertoireError> failure(
            application::RepertoireError::Kind kind,
            const QString &detail) {
            return std::unexpected(application::RepertoireError{kind, detail});
        }

        /** Returns an Invalid error explained by @p detail. */
        std::unexpected<application::RepertoireError> invalid(const QString &detail) {
            return failure(application::RepertoireError::Kind::Invalid, detail);
        }

        /** Returns @p key's text, as the file holds it. */
        QString keyText(const domain::PositionKey &key) {
            return QString::fromStdString(key.value());
        }

        /** Returns @p move's text, as the file holds it. */
        QString moveText(const domain::UCIMove &move) {
            return QString::fromStdString(move.value());
        }

        // Writing

        // [docs: write-records]
        /** Returns the file's name for @p colour. */
        QString colourName(domain::Colour colour) {
            switch (colour) {
            case domain::Colour::White:
                return "white";
            case domain::Colour::Black:
                return "black";
            }
            throw std::invalid_argument("Unknown colour");
        }

        /** Returns the `"results"` object for @p stats, which leaves out the games total. */
        QJsonObject resultsToJson(const domain::PositionStats &stats) {
            return {
                {"whiteWins", stats.whiteWins},
                {"draws", stats.draws},
                {"blackWins", stats.blackWins},
            };
        }

        /** Returns the `"snapshot"` object for @p snapshot, its moves in the explorer's order. */
        QJsonObject snapshotToJson(const domain::PositionMoves &snapshot) {
            QJsonArray moves;
            for (const auto &move : snapshot.moves)
                moves.append(
                    QJsonObject{
                        {"uci", moveText(move.uci)},
                        {"results", resultsToJson(move.stats)},
                    });
            return {{"results", resultsToJson(snapshot.stats)}, {"moves", moves}};
        }

        /** Returns the position record for @p node, whose key is @p key. */
        QJsonObject recordToJson(
            const domain::PositionKey &key,
            const domain::PositionGraph::Node &node) {
            QJsonArray moves;
            for (const auto &edge : node.edges)
                moves.append(
                    QJsonObject{
                        {"uci", moveText(edge.move)},
                        {"target", keyText(edge.target)},
                    });
            QJsonObject record{{"key", keyText(key)}, {"moves", moves}};
            if (node.explorer)
                record.insert("snapshot", snapshotToJson(*node.explorer));
            return record;
        }
        // [/docs: write-records]

        // Reading

        // [docs: read-version]
        /**
         * Reads the version in @p document.
         *
         * @returns whether the document comes from a newer minor version of the current major.
         */
        std::expected<bool, application::RepertoireError> readNewerFormat(
            const QJsonObject &document) {
            const auto version = document.value("version").toObject();
            const auto major = version.value("major").toInteger(-1);
            const auto minor = version.value("minor").toInteger(-1);
            if (major < 0 || minor < 0)
                return invalid("The file's format version is missing or not two whole numbers.");
            if (major != RepertoireJson::MAJOR)
                return failure(
                    application::RepertoireError::Kind::UnsupportedVersion,
                    QString(
                        "The file is in version %1.%2 of the repertoire format; this version "
                        "of CSRT reads version %3 files.")
                        .arg(major)
                        .arg(minor)
                        .arg(RepertoireJson::MAJOR));
            return minor > RepertoireJson::MINOR;
        }
        // [/docs: read-version]

        /** Reads the colour named by @p value. */
        std::expected<domain::Colour, application::RepertoireError> readColour(
            const QJsonValue &value) {
            const auto name = value.toString();
            if (name == "white")
                return domain::Colour::White;
            if (name == "black")
                return domain::Colour::Black;
            return invalid(QString("The colour \"%1\" is neither white nor black.").arg(name));
        }

        // [docs: read-results]
        /** Reads the `"results"` object @p value, about @p where, computing the games total. */
        std::expected<domain::PositionStats, application::RepertoireError> readResults(
            const QJsonValue &value,
            const QString &where) {
            const auto results = value.toObject();
            const std::int64_t whiteWins = results.value("whiteWins").toInteger(-1);
            const std::int64_t draws = results.value("draws").toInteger(-1);
            const std::int64_t blackWins = results.value("blackWins").toInteger(-1);
            if (whiteWins < 0 || draws < 0 || blackWins < 0)
                return invalid(
                    QString("The results of %1 are not three whole numbers of games.").arg(where));
            return domain::PositionStats{
                whiteWins + draws + blackWins,
                whiteWins,
                draws,
                blackWins};
        }
        // [/docs: read-results]

        /** Reads one move of a snapshot @p move, taken in the position @p key. */
        std::expected<domain::MoveData, application::RepertoireError> readSnapshotMove(
            const QJsonObject &move,
            const domain::PositionKey &key) {
            const auto uci = move.value("uci").toString();
            if (!domain::UCIMove::isValid(uci.toStdString()))
                return invalid(QString("The saved move \"%1\" in %2 is not a UCI move.")
                                   .arg(uci, keyText(key)));
            auto stats = readResults(move.value("results"), uci + " in " + keyText(key));
            if (!stats)
                return std::unexpected(stats.error());
            return domain::MoveData(domain::UCIMove(uci.toStdString()), *stats);
        }

        /** Reads the `"snapshot"` object @p value of the position @p key. */
        std::expected<domain::PositionMoves, application::RepertoireError> readSnapshot(
            const QJsonValue &value,
            const domain::PositionKey &key) {
            const auto snapshot = value.toObject();
            auto stats = readResults(snapshot.value("results"), keyText(key));
            if (!stats)
                return std::unexpected(stats.error());
            domain::PositionMoves result{key, *stats, {}};
            const auto moves = snapshot.value("moves").toArray();
            for (const auto &entry : moves) {
                auto move = readSnapshotMove(entry.toObject(), key);
                if (!move)
                    return std::unexpected(move.error());
                result.moves.push_back(*move);
            }
            return result;
        }

        // [docs: replay-positions]
        /**
         * Adds the recorded @p move from @p from to @p graph, checking it against the target the
         * file declares.
         *
         * @returns the position the move reaches.
         */
        std::expected<domain::PositionKey, application::RepertoireError> readMove(
            domain::PositionGraph &graph,
            const domain::PositionKey &from,
            const QJsonObject &move) {
            const auto uci = move.value("uci").toString();
            if (!domain::UCIMove::isValid(uci.toStdString()))
                return invalid(
                    QString("The move \"%1\" from %2 is not a UCI move.").arg(uci, keyText(from)));
            const auto target = graph.addMove(from, domain::UCIMove(uci.toStdString()));
            if (!target)
                return invalid(QString("The move %1 is illegal in %2.").arg(uci, keyText(from)));
            const auto declared = move.value("target").toString();
            if (keyText(*target) != declared)
                return invalid(QString("The move %1 from %2 reaches %3, not %4.")
                                   .arg(uci, keyText(from), keyText(*target), declared));
            return *target;
        }

        /**
         * Adds the moves and snapshot of the position @p key, from its record in @p records, to
         * @p graph.
         *
         * @returns the positions its moves reach, in the record's order.
         */
        std::expected<std::vector<domain::PositionKey>, application::RepertoireError> readPosition(
            domain::PositionGraph &graph,
            const domain::PositionKey &key,
            const Records &records) {
            const auto record = records.constFind(keyText(key));
            if (record == records.constEnd())
                return invalid(
                    QString("The file has no record for the position %1.").arg(keyText(key)));
            std::vector<domain::PositionKey> targets;
            const auto moves = record->value("moves").toArray();
            for (const auto &entry : moves) {
                auto target = readMove(graph, key, entry.toObject());
                if (!target)
                    return std::unexpected(target.error());
                targets.push_back(*target);
            }
            if (record->contains("snapshot")) {
                auto snapshot = readSnapshot(record->value("snapshot"), key);
                if (!snapshot)
                    return std::unexpected(snapshot.error());
                graph.setExplorerData(*snapshot);
            }
            return targets;
        }

        /** Indexes the position records in @p value by their keys. */
        std::expected<Records, application::RepertoireError> indexPositions(
            const QJsonValue &value) {
            if (!value.isArray())
                return invalid("The file has no list of positions.");
            Records records;
            const auto entries = value.toArray();
            for (const auto &entry : entries) {
                const auto key = entry.toObject().value("key");
                if (!key.isString())
                    return invalid("A position record in the file has no key.");
                records.insert(key.toString(), entry.toObject());
            }
            return records;
        }

        /**
         * Builds the graph from the position records in @p value, replaying each reached
         * position's moves breadth-first from the starting position. Records no move reaches are
         * ignored.
         */
        std::expected<domain::PositionGraph, application::RepertoireError> readGraph(
            const QJsonValue &value) {
            const auto records = indexPositions(value);
            if (!records)
                return std::unexpected(records.error());
            domain::PositionGraph graph;
            std::vector<domain::PositionKey> order{graph.root()};
            std::unordered_set<domain::PositionKey> seen{graph.root()};
            for (std::size_t next = 0; next < order.size(); ++next) {
                const domain::PositionKey key = order[next]; // A copy: order grows below.
                const auto targets = readPosition(graph, key, *records);
                if (!targets)
                    return std::unexpected(targets.error());
                for (const auto &target : *targets)
                    if (seen.insert(target).second)
                        order.push_back(target);
            }
            return graph;
        }
        // [/docs: replay-positions]
    } // namespace

    QJsonObject RepertoireJson::toJson(const domain::Repertoire &repertoire) {
        const auto &graph = repertoire.graph;
        QJsonArray positions;
        for (const auto &key : graph.positions())
            positions.append(recordToJson(key, *graph.node(key)));
        return {
            {"format", FORMAT_NAME},
            {"version", QJsonObject{{"major", MAJOR}, {"minor", MINOR}}},
            {"colour", colourName(repertoire.colour)},
            {"positions", positions},
        };
    }

    std::expected<application::LoadedRepertoire, application::RepertoireError>
    RepertoireJson::fromJson(const QJsonObject &document) {
        if (document.value("format").toString() != FORMAT_NAME)
            return failure(
                application::RepertoireError::Kind::NotARepertoire,
                "The file is not a CSRT repertoire.");
        const auto newerFormat = readNewerFormat(document);
        if (!newerFormat)
            return std::unexpected(newerFormat.error());
        const auto colour = readColour(document.value("colour"));
        if (!colour)
            return std::unexpected(colour.error());
        auto graph = readGraph(document.value("positions"));
        if (!graph)
            return std::unexpected(graph.error());
        return application::LoadedRepertoire{
            domain::Repertoire{*colour, std::move(*graph)},
            *newerFormat};
    }
} // namespace csrt::data
