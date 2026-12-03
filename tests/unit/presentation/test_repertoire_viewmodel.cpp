//
// Created by Lecka on 21/09/2025.
//

#include "test_repertoire_viewmodel.h"

// DEPRECATED: include paths must not use "../".
#include "../../test_utils.h"
#include "types/collections.h"


namespace csrt::test {
    void TestRepertoireViewmodel::initTestCase() {
        m_rep_viewmodel = new presentation::RepertoireViewModel(this);
    }

    void TestRepertoireViewmodel::cleanupTestCase() {
        delete m_rep_viewmodel;
    }

    void TestRepertoireViewmodel::init() {

    }

    void TestRepertoireViewmodel::cleanup() {
        m_rep_viewmodel->setFen(domain::FEN::startingPosition());
    }

    void TestRepertoireViewmodel::testSetEmptyRepertoire() {
        QSignalSpy spy(m_rep_viewmodel, &presentation::RepertoireViewModel::moveListChanged);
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
        QSignalSpy spy(m_rep_viewmodel, &presentation::RepertoireViewModel::moveListChanged);
        const domain::MoveData moveData{{"d2d4"}, {5, 3, 1, 1}};
        m_rep_viewmodel->addNextMove(moveData);
        QCOMPARE(spy.count(), 1);
        spy.pop_front();
        m_rep_viewmodel->setFen(domain::FEN::startingPosition());
        QCOMPARE(spy.count(), 1);
        auto moves = spy.takeFirst().at(0).value<QList<domain::MoveData>>();
        QVERIFY2(moves.contains<domain::MoveData>(moveData), "Added Move not found in emitted move list");
    }

    void TestRepertoireViewmodel::testRemoveMove() {
        QSignalSpy spy(m_rep_viewmodel, &presentation::RepertoireViewModel::moveListChanged);
        const domain::MoveData moveData{{"e2e4"}, {10, 4, 2, 4}};
        m_rep_viewmodel->removeMove(moveData);
        QCOMPARE(spy.count(), 1);
        spy.pop_front();
        m_rep_viewmodel->setFen(domain::FEN::startingPosition());
        QCOMPARE(spy.count(), 1);
        auto moves = spy.takeFirst().at(0).value<QList<domain::MoveData>>();
        QVERIFY2(!moves.contains<domain::MoveData>(moveData), "Removed Move still found in emitted move list");
    }
}

QTEST_MAIN(csrt::test::TestRepertoireViewmodel)
#include "test_repertoire_viewmodel.moc"
