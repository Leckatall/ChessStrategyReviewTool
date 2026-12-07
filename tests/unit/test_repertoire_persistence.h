/**
 * @file
 * Tests for data::RepertoirePersistence.
 */

#ifndef CHESSREPO_TEST_REPERTOIRE_PERSISTENCE_H
#define CHESSREPO_TEST_REPERTOIRE_PERSISTENCE_H
#include <QtTest/QtTest>
#include <qtemporarydir.h>

#include "persistence/repertoire_persistence.h"
#include "repertoire/repertoire.h"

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
} // namespace csrt::test

#endif //CHESSREPO_TEST_REPERTOIRE_PERSISTENCE_H
