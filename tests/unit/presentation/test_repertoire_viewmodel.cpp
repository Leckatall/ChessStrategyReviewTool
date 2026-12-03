//
// Created by Lecka on 21/09/2025.
//

#include "test_repertoire_viewmodel.h"

#include "test_utils.h"
#include "types/collections.h"


namespace csrt::test {
    void TestRepertoireViewmodel::init() {
        // The test repertoire's root is the starting position, with an e2e4 edge.
        m_repertoire = std::make_unique<domain::RepertoireData>(createTestRepertoire());
        m_session = std::make_unique<application::Session>();
        m_rep_viewmodel = std::make_unique<presentation::RepertoireViewModel>(*m_repertoire, *m_session);
    }

    void TestRepertoireViewmodel::cleanup() {
        m_rep_viewmodel.reset();
        m_session.reset();
        m_repertoire.reset();
    }

    void TestRepertoireViewmodel::testSetEmptyRepertoire() {
        QSignalSpy spy(m_rep_viewmodel.get(), &presentation::RepertoireViewModel::moveListChanged);
        m_rep_viewmodel->setRepertoire({});
        QCOMPARE(spy.count(), 1);
        auto moves = spy.takeFirst().at(0).value<QList<domain::MoveData>>();
        QCOMPARE(moves.size(), 0);
    }

    void TestRepertoireViewmodel::testSetAndGetRepertoire() {
        const domain::RepertoireData repertoire = createTestRepertoire();
        m_rep_viewmodel->setRepertoire(repertoire);
        QCOMPARE(m_rep_viewmodel->getRepertoire(), repertoire);
    }

    void TestRepertoireViewmodel::testAddMove() {
        QSignalSpy spy(m_rep_viewmodel.get(), &presentation::RepertoireViewModel::moveListChanged);
        const domain::MoveData moveData{{"d2d4"}, {5, 3, 1, 1}};
        m_rep_viewmodel->addNextMove(moveData);
        QCOMPARE(spy.count(), 1);
        spy.pop_front();
        // Back to the starting position, where the added move should now be listed.
        m_session->undoMove();
        QCOMPARE(spy.count(), 1);
        auto moves = spy.takeFirst().at(0).value<QList<domain::MoveData>>();
        QVERIFY2(moves.contains<domain::MoveData>(moveData), "Added Move not found in emitted move list");
    }

    void TestRepertoireViewmodel::testRemoveMove() {
        QSignalSpy spy(m_rep_viewmodel.get(), &presentation::RepertoireViewModel::moveListChanged);
        const domain::MoveData moveData{{"e2e4"}, {10, 4, 2, 4}};
        m_rep_viewmodel->removeMove(moveData);
        QCOMPARE(spy.count(), 1);
        auto moves = spy.takeFirst().at(0).value<QList<domain::MoveData>>();
        QVERIFY2(!moves.contains<domain::MoveData>(moveData), "Removed Move still found in emitted move list");
    }
}

QTEST_MAIN(csrt::test::TestRepertoireViewmodel)
#include "test_repertoire_viewmodel.moc"
