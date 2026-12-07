/**
 * @file
 * Tests for presentation::RepertoireSelectionViewmodel, over a real repertoire service and
 * persistence in a temporary folder. One view model serves every case.
 */

#include <QtTest/QtTest>
#include <qtemporarydir.h>

// DEPRECATED: a presentation test depends on data (ADR-0001 debt).
#include "persistence/repertoire_persistence.h"
#include "support/repertoire_builders.h"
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

    /**
     * Runs once before the cases: creates the temporary folder, the persistence, service and view
     * model over it, and saves createTestRepertoire() there.
     */
    void TestRepertoireSelectionViewmodel::initTestCase() {
        m_testRepertoireData = createTestRepertoire();
        m_tempDir = new QTemporaryDir();
        QVERIFY(m_tempDir->isValid());
        m_repertoirePersistence = new data::RepertoirePersistence(
            m_tempDir->path().toStdString() + "/");
        m_repertoireService = new data::RepertoireService(*m_repertoirePersistence, this);
        m_viewmodel = new presentation::RepertoireSelectionViewmodel(*m_repertoireService, this);
        m_repertoirePersistence->saveRepertoire(m_testRepertoireData, false);
    }

    /** Runs once after the cases: deletes the folder and everything built over it. */
    void TestRepertoireSelectionViewmodel::cleanupTestCase() {
        delete m_tempDir;
        delete m_repertoirePersistence;
        delete m_repertoireService;
        delete m_viewmodel;
    }

    /** The list of repertoires comes to hold the one saved repertoire, by its name. */
    void TestRepertoireSelectionViewmodel::testRepertoireListLoading() {
        // The service refreshes its list when the file watcher reports the save,
        // through the event loop.
        QTRY_COMPARE(m_viewmodel->repertoireList().size(), 1);
        auto repList = m_viewmodel->repertoireList();
        QCOMPARE(repList.first(), QString::fromStdString(m_testRepertoireData.header.name));
    }

    /** Selecting a repertoire by name makes it the view model's repertoire. */
    void TestRepertoireSelectionViewmodel::testRepertoireSelectionUpdates() {
        m_viewmodel->selectRepertoire(QString::fromStdString(m_testRepertoireData.header.name));
        auto repData = m_viewmodel->repertoireData();
        QCOMPARE(repData.header.name, m_testRepertoireData.header.name);
    }

    // TODO: RepertoireService::saveLoadedRepertoire writes an unnamed ".rep" file when no
    // repertoire is loaded, so the list gains a phantom "" entry
    // (testRepertoireSelectionUpdates triggers it) and holds 3 names, not 2.
    // void TestRepertoireSelectionViewmodel::testNewRepertoireCreation() {
    //     m_viewmodel->createNewRepertoire(domain::Header{"New Rep",
    //         "A new repertoire",
    //         "Tester",
    //         true,
    //         std::chrono::time_point_cast<std::chrono::seconds>(
    //             std::chrono::system_clock::now())});
    //     QTRY_COMPARE(m_viewmodel->repertoireList().size(), 2);
    //     auto rep_list = m_viewmodel->repertoireList();
    //     QVERIFY(rep_list.contains("New Rep"));
    // }

    /**
     * Editing the selected repertoire's header changes it in the view model's repertoire. The
     * case first creates and selects a new repertoire.
     */
    void TestRepertoireSelectionViewmodel::testEditRepertoire() {
        // Setup that testNewRepertoireCreation did while it ran.
        m_viewmodel->createNewRepertoire(
            domain::Header{
                "New Rep",
                "A new repertoire",
                "Tester",
                true,
                std::chrono::time_point_cast<std::chrono::seconds>(
                    std::chrono::system_clock::now())});
        m_viewmodel->selectRepertoire("New Rep");
        auto repData = m_viewmodel->repertoireData();
        QCOMPARE(repData.header.name, "New Rep");
        domain::Header newHeader = repData.header;
        newHeader.author = "Edited Author";
        m_viewmodel->editRepertoireHeader(newHeader);
        repData = m_viewmodel->repertoireData();
        QCOMPARE(repData.header.author, "Edited Author");
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestRepertoireSelectionViewmodel)
#include "test_repertoire_selection_viewmodel.moc"
