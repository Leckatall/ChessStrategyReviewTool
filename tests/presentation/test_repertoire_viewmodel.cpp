/**
 * @file
 * Tests for presentation::RepertoireViewModel, on createTestRepertoire() and a real session.
 */

#include <memory>
#include <QtTest/QtTest>

#include "repertoire/repertoire.h"
#include "session/session.h"
#include "support/repertoire_builders.h"
#include "types/collections.h"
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

    /**
     * Runs before each test: builds a fresh repertoire from createTestRepertoire(), a session at
     * the starting position, and the view model over both.
     */
    void TestRepertoireViewmodel::init() {
        // The test repertoire's root is the starting position, with an e2e4 edge.
        m_repertoire = std::make_unique<domain::RepertoireData>(createTestRepertoire());
        m_session = std::make_unique<application::Session>();
        m_repViewmodel =
            std::make_unique<presentation::RepertoireViewModel>(*m_repertoire, *m_session);
    }

    /** Runs after each test: destroys the view model before the session and repertoire. */
    void TestRepertoireViewmodel::cleanup() {
        m_repViewmodel.reset();
        m_session.reset();
        m_repertoire.reset();
    }

    /**
     * Setting an empty repertoire emits RepertoireViewModel::moveListChanged() once, with no
     * moves.
     */
    void TestRepertoireViewmodel::testSetEmptyRepertoire() {
        QSignalSpy spy(m_repViewmodel.get(), &presentation::RepertoireViewModel::moveListChanged);
        m_repViewmodel->setRepertoire({});
        QCOMPARE(spy.count(), 1);
        auto moves = spy.takeFirst().at(0).value<QList<domain::MoveData>>();
        QCOMPARE(moves.size(), 0);
    }

    /** A repertoire that is set is the one the view model then returns. */
    void TestRepertoireViewmodel::testSetAndGetRepertoire() {
        const domain::RepertoireData repertoire = createTestRepertoire();
        m_repViewmodel->setRepertoire(repertoire);
        QCOMPARE(m_repViewmodel->repertoire(), repertoire);
    }

    /**
     * Adding a move from the current position emits RepertoireViewModel::moveListChanged() once,
     * and after undoing back to that position the move list includes the added move.
     */
    void TestRepertoireViewmodel::testAddMove() {
        QSignalSpy spy(m_repViewmodel.get(), &presentation::RepertoireViewModel::moveListChanged);
        const domain::MoveData moveData{{"d2d4"}, {5, 3, 1, 1}};
        m_repViewmodel->addNextMove(moveData);
        QCOMPARE(spy.count(), 1);
        spy.pop_front();
        // Back to the starting position, where the added move should now be listed.
        m_session->undoMove();
        QCOMPARE(spy.count(), 1);
        auto moves = spy.takeFirst().at(0).value<QList<domain::MoveData>>();
        QVERIFY2(
            moves.contains<domain::MoveData>(moveData),
            "Added Move not found in emitted move list");
    }

    /**
     * Removing a move of the current position emits RepertoireViewModel::moveListChanged() once,
     * with a move list that no longer includes it.
     */
    void TestRepertoireViewmodel::testRemoveMove() {
        QSignalSpy spy(m_repViewmodel.get(), &presentation::RepertoireViewModel::moveListChanged);
        const domain::MoveData moveData{{"e2e4"}, {10, 4, 2, 4}};
        m_repViewmodel->removeMove(moveData);
        QCOMPARE(spy.count(), 1);
        auto moves = spy.takeFirst().at(0).value<QList<domain::MoveData>>();
        QVERIFY2(
            !moves.contains<domain::MoveData>(moveData),
            "Removed Move still found in emitted move list");
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestRepertoireViewmodel)
#include "test_repertoire_viewmodel.moc"
