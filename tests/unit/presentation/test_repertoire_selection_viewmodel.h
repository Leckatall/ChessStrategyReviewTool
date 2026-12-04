//
// Created by Lecka on 24/09/2025.
//

#ifndef CHESSREPO_TEST_REPERTOIRE_SELECTION_VIEWMODEL_H
#define CHESSREPO_TEST_REPERTOIRE_SELECTION_VIEWMODEL_H

#include <QtTest/QtTest>
#include <qtemporarydir.h>

// DEPRECATED: a presentation test depends on data (ADR-0001 debt).
#include "persistence/repertoire_persistence.h"
#include "test_utils.h"
#include "viewmodels/repertoire_selection_viewmodel.h"

namespace csrt::test {
    class TestRepertoireSelectionViewmodel : public QObject
    {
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
        domain::RepertoireData m_testRepertoireData;
        QTemporaryDir *m_tempDir;
        data::RepertoirePersistence *m_repertoirePersistence;
        data::RepertoireService *m_repertoireService;
        presentation::RepertoireSelectionViewmodel *m_viewmodel;
    };
} // namespace csrt::test

#endif //CHESSREPO_TEST_REPERTOIRE_SELECTION_VIEWMODEL_H
