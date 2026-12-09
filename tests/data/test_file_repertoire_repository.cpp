/**
 * @file
 * Tests for data::FileRepertoireRepository on files in a temporary folder.
 */

#include <optional>
#include <QDir>
#include <QFile>
#include <QStringList>
#include <QTemporaryDir>
#include <QtTest/QTest>

#include "explorer/position_moves.h"
#include "explorer/position_stats.h"
#include "notation/colour.h"
#include "notation/uci_move.h"
#include "repertoire/file_repertoire_repository.h"
#include "repertoire/repertoire.h"

using csrt::application::RepertoireError;
using csrt::data::FileRepertoireRepository;
using csrt::domain::Colour;
using csrt::domain::PositionMoves;
using csrt::domain::PositionStats;
using csrt::domain::Repertoire;
using csrt::domain::UCIMove;

namespace {
    /** Returns a Black repertoire holding 1.e4 c5 and a snapshot on the root. */
    Repertoire sicilian() {
        Repertoire repertoire{Colour::Black, {}};
        auto &graph = repertoire.graph;
        const auto afterE4 = graph.addMove(graph.root(), UCIMove("e2e4"));
        graph.addMove(*afterE4, UCIMove("c7c5"));
        graph.setExplorerData(PositionMoves{graph.root(), PositionStats{6, 1, 2, 3}, {}});
        return repertoire;
    }

    /** Returns a White repertoire holding 1.d4. */
    Repertoire queensPawn() {
        Repertoire repertoire{Colour::White, {}};
        repertoire.graph.addMove(repertoire.graph.root(), UCIMove("d2d4"));
        return repertoire;
    }

    /** Returns the contents of the file at @p path, or no value if it can't be read. */
    std::optional<QByteArray> contents(const QString &path) {
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly))
            return std::nullopt;
        return file.readAll();
    }

    /** Writes @p bytes to a new file at @p path, returning whether it succeeded. */
    bool writeFile(const QString &path, const QByteArray &bytes) {
        QFile file(path);
        return file.open(QIODevice::WriteOnly) && file.write(bytes) == bytes.size();
    }

    /** Returns the kind of error @p result holds, or no value if it succeeded. */
    template<typename Result>
    std::optional<RepertoireError::Kind> errorKind(const Result &result) {
        if (result)
            return std::nullopt;
        return result.error().kind;
    }
} // namespace

namespace csrt::test {
    /** Tests of data::FileRepertoireRepository against real files. */
    class TestFileRepertoireRepository : public QObject {
        Q_OBJECT
    private slots:
        void savesAndLoadsRepertoire();
        void saveReplacesExistingFile();
        void loadReportsMissingFile();
        void loadReportsNonJson();
        void failedSaveKeepsOldFile();
        void saveIntoMissingFolderFails();
    };

    /** A saved repertoire loads back equal, not marked as a newer format. */
    void TestFileRepertoireRepository::savesAndLoadsRepertoire() {
        QTemporaryDir folder;
        QVERIFY(folder.isValid());
        const auto path = folder.filePath("sicilian.csrt");
        FileRepertoireRepository repository;

        QVERIFY(repository.save(path, sicilian()));
        const auto loaded = repository.load(path);
        QVERIFY(loaded);
        QCOMPARE(loaded->repertoire, sicilian());
        QVERIFY(!loaded->newerFormat);
    }

    /**
     * Saving to a path that holds a repertoire replaces it, as Save As onto the open file does.
     */
    void TestFileRepertoireRepository::saveReplacesExistingFile() {
        QTemporaryDir folder;
        QVERIFY(folder.isValid());
        const auto path = folder.filePath("repertoire.csrt");
        FileRepertoireRepository repository;

        QVERIFY(repository.save(path, sicilian()));
        QVERIFY(repository.save(path, queensPawn()));
        const auto loaded = repository.load(path);
        QVERIFY(loaded);
        QCOMPARE(loaded->repertoire, queensPawn());
    }

    /** Loading a file that doesn't exist is Unreadable, with an explanation. */
    void TestFileRepertoireRepository::loadReportsMissingFile() {
        QTemporaryDir folder;
        QVERIFY(folder.isValid());
        const auto loaded = FileRepertoireRepository().load(folder.filePath("missing.csrt"));
        QCOMPARE(errorKind(loaded), std::optional(RepertoireError::Kind::Unreadable));
        QVERIFY(!loaded.error().detail.isEmpty());
    }

    /** A file that isn't JSON, and a JSON file that isn't an object, are not repertoires. */
    void TestFileRepertoireRepository::loadReportsNonJson() {
        QTemporaryDir folder;
        QVERIFY(folder.isValid());
        const auto text = folder.filePath("notes.csrt");
        const auto array = folder.filePath("array.csrt");
        QVERIFY(writeFile(text, "1.e4 c5 is the Sicilian"));
        QVERIFY(writeFile(array, "[1, 2, 3]"));
        FileRepertoireRepository repository;

        QCOMPARE(
            errorKind(repository.load(text)),
            std::optional(RepertoireError::Kind::NotARepertoire));
        QCOMPARE(
            errorKind(repository.load(array)),
            std::optional(RepertoireError::Kind::NotARepertoire));
    }

    /**
     * A save that fails is Unwritable and leaves the previous file's bytes as they were, with no
     * temporary file left beside it. Making the existing file read-only is what makes it fail.
     */
    void TestFileRepertoireRepository::failedSaveKeepsOldFile() {
        QTemporaryDir folder;
        QVERIFY(folder.isValid());
        const auto path = folder.filePath("repertoire.csrt");
        FileRepertoireRepository repository;
        QVERIFY(repository.save(path, sicilian()));
        const auto before = contents(path);
        QVERIFY(before);

        const auto permissions = QFile::permissions(path);
        QVERIFY(QFile::setPermissions(path, QFile::ReadOwner | QFile::ReadUser));
        const auto saved = repository.save(path, queensPawn());
        const auto after = contents(path);
        const auto files = QDir(folder.path()).entryList(QDir::Files);
        QVERIFY(QFile::setPermissions(path, permissions));

        QCOMPARE(errorKind(saved), std::optional(RepertoireError::Kind::Unwritable));
        QVERIFY(!saved.error().detail.isEmpty());
        QCOMPARE(after, before);
        QCOMPARE(files, QStringList{"repertoire.csrt"});
    }

    /** Saving into a folder that doesn't exist is Unwritable. */
    void TestFileRepertoireRepository::saveIntoMissingFolderFails() {
        QTemporaryDir folder;
        QVERIFY(folder.isValid());
        const auto path = folder.filePath("missing/repertoire.csrt");
        const auto saved = FileRepertoireRepository().save(path, sicilian());
        QCOMPARE(errorKind(saved), std::optional(RepertoireError::Kind::Unwritable));
        QVERIFY(!QFile::exists(path));
    }
} // namespace csrt::test

QTEST_APPLESS_MAIN(csrt::test::TestFileRepertoireRepository)
#include "test_file_repertoire_repository.moc"
