//
// Created by Lecka on 20/09/2025.
//

#include "test_repertoire_persistence.h"

#include <iostream>

#include "test_utils.h"
namespace csrt::test {
    void TestRepertoirePersistence::initTestCase() {
    m_tempDir = new QTemporaryDir();
    QVERIFY(m_tempDir->isValid());
    m_persistence = new data::RepertoirePersistence(m_tempDir->path().toStdString() + "/");
}

void TestRepertoirePersistence::cleanupTestCase() {
    delete m_persistence;
    delete m_tempDir;
}

void TestRepertoirePersistence::init() {
}

void TestRepertoirePersistence::cleanup() {

}

void TestRepertoirePersistence::testSaveAndLoad() {
    // Arrange
    auto originalRepertoire = createTestRepertoire();

    // Act
    QVERIFY_THROWS_NO_EXCEPTION(m_persistence->saveRepertoire(originalRepertoire));

    auto newPersistence = new data::RepertoirePersistence(m_tempDir->path().toStdString() + "/");
    auto loadedRepertoire = newPersistence->getRepertoire(originalRepertoire.header.name);

    // Assert
    QCOMPARE(originalRepertoire, loadedRepertoire);
}

void TestRepertoirePersistence::testCaching() {
    // Saving caches the repertoire, so it still loads once its file is gone.
    auto repertoire = createTestRepertoire();

    QVERIFY(m_persistence->saveRepertoire(repertoire));
    QVERIFY(QFile::remove(m_tempDir->filePath(QString::fromStdString(repertoire.header.name) + ".rep")));

    // No event loop runs here, so the file watcher can't clear the cache before this load.
    QCOMPARE(m_persistence->getRepertoire(repertoire.header.name), repertoire);
}

void TestRepertoirePersistence::testFileNotFound() {
    QString nonExistentFile = "does_not_exist";

    QVERIFY(m_persistence->getRepertoire(nonExistentFile.toStdString()) == domain::RepertoireData{});
}

void TestRepertoirePersistence::testRoundTripPreservation() {
    // Create complex test data
    auto original = createTestRepertoire();
    // Add complex nested data, optional fields, edge cases...

    // Save and load
    m_persistence->saveRepertoire(original);
    auto loaded = m_persistence->getRepertoire(original.header.name);

    // Deep comparison - you might want to implement operator== for your types
    QVERIFY(original == loaded);
}

}
QTEST_GUILESS_MAIN(csrt::test::TestRepertoirePersistence)
//#include "test_repertoire_persistence.moc"
