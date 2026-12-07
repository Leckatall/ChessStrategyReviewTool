/**
 * @file
 * Tests for presentation::RepertoireSelectionViewmodel.
 */

#ifndef CHESSREPO_TEST_REPERTOIRE_SELECTION_VIEWMODEL_H
#define CHESSREPO_TEST_REPERTOIRE_SELECTION_VIEWMODEL_H

#include <QtTest/QtTest>
#include <qtemporarydir.h>

// DEPRECATED: a presentation test depends on data (ADR-0001 debt).
#include "persistence/repertoire_persistence.h"
#include "test_utils.h"
#include "viewmodels/repertoire_selection_viewmodel.h"

namespace csrt::test {
    /**
     * Tests of presentation::RepertoireSelectionViewmodel: listing, selecting, creating and
     * editing repertoires saved in a temporary folder. The cases share one view model, set up
     * once, so they depend on running in declaration order.
     */
    class TestRepertoireSelectionViewmodel : public QObject {
        Q_OBJECT

    private slots:
        void initTestCase();

        void cleanupTestCase();

        // void init();
        //
        // void cleanup();

        void testRepertoireListLoading();
        void testRepertoireSelectionUpdates();
        // void testRepertoireSavePropogation(); ???
        //void testRepertoireDeletion(); TODO
        // TODO: re-enable once RepertoireService stops saving an unnamed repertoire (see the .cpp).
        // void testNewRepertoireCreation();
        void testEditRepertoire();

    private:
        /// The createTestRepertoire() repertoire, saved to m_tempDir before the cases run.
        domain::RepertoireData m_testRepertoireData;
        /// The folder the repertoires are saved in. Owned here; deleted in cleanupTestCase().
        QTemporaryDir *m_tempDir;
        /// Saves and loads repertoires in m_tempDir. Owned here; deleted in cleanupTestCase().
        data::RepertoirePersistence *m_repertoirePersistence;
        /// The service the view model works through, over m_repertoirePersistence. Deleted in
        /// cleanupTestCase().
        data::RepertoireService *m_repertoireService;
        /// The view model under test, over m_repertoireService. Deleted in cleanupTestCase().
        presentation::RepertoireSelectionViewmodel *m_viewmodel;
    };
} // namespace csrt::test

#endif //CHESSREPO_TEST_REPERTOIRE_SELECTION_VIEWMODEL_H
