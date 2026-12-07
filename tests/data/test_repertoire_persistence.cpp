/**
 * @file
 * Tests for data::RepertoirePersistence, saving createTestRepertoire() in a temporary folder.
 */

#include <iostream>
#include <QtTest/QtTest>
#include <qtemporarydir.h>

#include "persistence/repertoire_persistence.h"
#include "repertoire/repertoire.h"
#include "support/repertoire_builders.h"
namespace csrt::test {
    /**
     * Tests of data::RepertoirePersistence: saving, loading and caching repertoires in a temporary
     * folder. The cases share one persistence, set up once.
     */
    class TestRepertoirePersistence : public QObject {
        Q_OBJECT
    private slots:
        void initTestCase();
        void cleanupTestCase();

        void init();
        void cleanup();

        void testSaveAndLoad();
        void testCaching();
        void testFileNotFound();
        //void testInvalidData();
        void testRoundTripPreservation();

    private:
        /// The persistence under test, over m_tempDir. Owned here; deleted in cleanupTestCase().
        data::RepertoirePersistence *m_persistence;
        /// The folder repertoires are saved in. Owned here; deleted in cleanupTestCase().
        QTemporaryDir *m_tempDir;
    };

    /** Runs once before the cases: creates the temporary folder and the persistence over it. */
    void TestRepertoirePersistence::initTestCase() {
        m_tempDir = new QTemporaryDir();
        QVERIFY(m_tempDir->isValid());
        m_persistence = new data::RepertoirePersistence(m_tempDir->path().toStdString() + "/");
    }

    /** Runs once after the cases: deletes the persistence and the folder with its files. */
    void TestRepertoirePersistence::cleanupTestCase() {
        delete m_persistence;
        delete m_tempDir;
    }

    /** Runs before each case. Does nothing. */
    void TestRepertoirePersistence::init() {}

    /** Runs after each case. Does nothing. */
    void TestRepertoirePersistence::cleanup() {}

    /**
     * A saved repertoire, loaded by name through a second persistence over the same folder, so
     * from its file rather than a cache, equals the original.
     */
    void TestRepertoirePersistence::testSaveAndLoad() {
        // Arrange
        auto originalRepertoire = createTestRepertoire();

        // Act
        QVERIFY_THROWS_NO_EXCEPTION(m_persistence->saveRepertoire(originalRepertoire));

        auto newPersistence = new data::RepertoirePersistence(
            m_tempDir->path().toStdString() + "/");
        auto loadedRepertoire = newPersistence->repertoire(originalRepertoire.header.name);

        // Assert
        QCOMPARE(originalRepertoire, loadedRepertoire);
    }

    /** Saving caches the repertoire, so it still loads once its file is gone. */
    void TestRepertoirePersistence::testCaching() {
        auto repertoire = createTestRepertoire();

        QVERIFY(m_persistence->saveRepertoire(repertoire));
        QVERIFY(
            QFile::remove(
                m_tempDir->filePath(QString::fromStdString(repertoire.header.name) + ".rep")));

        // No event loop runs here, so the file watcher can't clear the cache before this load.
        QCOMPARE(m_persistence->repertoire(repertoire.header.name), repertoire);
    }

    /** Loading a name with no saved repertoire returns an empty domain::RepertoireData. */
    void TestRepertoirePersistence::testFileNotFound() {
        QString nonExistentFile = "does_not_exist";

        QVERIFY(
            m_persistence->repertoire(nonExistentFile.toStdString()) == domain::RepertoireData{});
    }

    /**
     * A repertoire saved and loaded through the same persistence equals the original. The load
     * can come from the cache, and the repertoire has none of the extra data the body's comment
     * plans, so this checks less than testSaveAndLoad().
     */
    void TestRepertoirePersistence::testRoundTripPreservation() {
        // Create complex test data
        auto original = createTestRepertoire();
        // Add complex nested data, optional fields, edge cases...

        // Save and load
        m_persistence->saveRepertoire(original);
        auto loaded = m_persistence->repertoire(original.header.name);

        // Deep comparison - you might want to implement operator== for your types
        QVERIFY(original == loaded);
    }

} // namespace csrt::test
QTEST_GUILESS_MAIN(csrt::test::TestRepertoirePersistence)
#include "test_repertoire_persistence.moc"
