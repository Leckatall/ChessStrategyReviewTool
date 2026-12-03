//
// Created by Lecka on 20/09/2025.
//

#include "test_repertoire_persistence.h"

#include <iostream>

#include "test_utils.h"
namespace csrt::test {
    void TestRepertoirePersistence::initTestCase() {
    temp_dir = new QTemporaryDir();
    QVERIFY(temp_dir->isValid());
    persistence = new data::RepertoirePersistence(temp_dir->path().toStdString() + "/");
}

void TestRepertoirePersistence::cleanupTestCase() {
    delete persistence;
    delete temp_dir;
}

void TestRepertoirePersistence::init() {
}

void TestRepertoirePersistence::cleanup() {

}

void TestRepertoirePersistence::testSaveAndLoad() {
    // Arrange
    auto originalRepertoire = createTestRepertoire();

    // Act
    QVERIFY_THROWS_NO_EXCEPTION(persistence->save_repertoire(originalRepertoire));

    auto new_persistence = new data::RepertoirePersistence(temp_dir->path().toStdString() + "/");
    auto loadedRepertoire = new_persistence->get_repertoire(originalRepertoire.header.name);

    // Assert
    QCOMPARE(originalRepertoire, loadedRepertoire);
}

void TestRepertoirePersistence::testCaching() {
    // Saving caches the repertoire, so it still loads once its file is gone.
    auto repertoire = createTestRepertoire();

    QVERIFY(persistence->save_repertoire(repertoire));
    QVERIFY(QFile::remove(temp_dir->filePath(QString::fromStdString(repertoire.header.name) + ".rep")));

    // No event loop runs here, so the file watcher can't clear the cache before this load.
    QCOMPARE(persistence->get_repertoire(repertoire.header.name), repertoire);
}

void TestRepertoirePersistence::testFileNotFound() {
    QString nonExistentFile = "does_not_exist";

    QVERIFY(persistence->get_repertoire(nonExistentFile.toStdString()) == domain::RepertoireData{});
}

void TestRepertoirePersistence::testRoundTripPreservation() {
    // Create complex test data
    auto original = createTestRepertoire();
    // Add complex nested data, optional fields, edge cases...

    // Save and load
    persistence->save_repertoire(original);
    auto loaded = persistence->get_repertoire(original.header.name);

    // Deep comparison - you might want to implement operator== for your types
    QVERIFY(original == loaded);
}

}
QTEST_GUILESS_MAIN(csrt::test::TestRepertoirePersistence)
//#include "test_repertoire_persistence.moc"
