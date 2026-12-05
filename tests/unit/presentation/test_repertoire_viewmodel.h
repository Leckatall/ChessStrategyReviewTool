//
// Created by Lecka on 21/09/2025.
//

#ifndef CHESSREPO_TEST_REPERTOIRE_VIEWMODEL_H
#define CHESSREPO_TEST_REPERTOIRE_VIEWMODEL_H

#include <memory>
#include <QtTest/QtTest>

#include "repertoire/repertoire.h"
#include "session/session.h"
#include "viewmodels/repertoire_viewmodel.h"

namespace csrt::test {
    class TestRepertoireViewmodel : public QObject {
        Q_OBJECT
    private slots:
        void init();    // Runs before each test
        void cleanup(); // Runs after each test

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
        std::unique_ptr<domain::RepertoireData> m_repertoire;
        std::unique_ptr<application::Session> m_session;
        std::unique_ptr<presentation::RepertoireViewModel> m_repViewmodel;
    };
} // namespace csrt::test

#endif //CHESSREPO_TEST_REPERTOIRE_VIEWMODEL_H
