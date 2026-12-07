/**
 * @file
 * Tests for presentation::RepertoireViewModel.
 */

#ifndef CHESSREPO_TEST_REPERTOIRE_VIEWMODEL_H
#define CHESSREPO_TEST_REPERTOIRE_VIEWMODEL_H

#include <memory>
#include <QtTest/QtTest>

#include "repertoire/repertoire.h"
#include "session/session.h"
#include "viewmodels/repertoire_viewmodel.h"

namespace csrt::test {
    /**
     * Tests of presentation::RepertoireViewModel: setting the repertoire, and adding and removing
     * moves. Each case gets a fresh view model on createTestRepertoire() and a real
     * application::Session.
     */
    class TestRepertoireViewmodel : public QObject {
        Q_OBJECT
    private slots:
        void init();
        void cleanup();

        void testSetEmptyRepertoire();
        void testSetAndGetRepertoire();
        void testAddMove();
        void testRemoveMove();
        //void testEmitSaveRepertoire(); // Maybe?? Might Handle it in the QMenu
        // void testDisplayMoves();
        // TODO void testMoveClicked();

    private:
        // Declared in this order so the view model is destroyed
        // before the repertoire and session it references.
        /// The repertoire the view model edits.
        std::unique_ptr<domain::RepertoireData> m_repertoire;
        /// The session whose position the view model follows.
        std::unique_ptr<application::Session> m_session;
        /// The view model under test, referencing m_repertoire and m_session.
        std::unique_ptr<presentation::RepertoireViewModel> m_repViewmodel;
    };
} // namespace csrt::test

#endif //CHESSREPO_TEST_REPERTOIRE_VIEWMODEL_H
