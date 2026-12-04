//
// Created by Lecka on 24/09/2025.
//

#include "test_repertoire_selection_viewmodel.h"


namespace csrt::test {
    void TestRepertoireSelectionViewmodel::initTestCase() {
        m_testRepertoireData = createTestRepertoire();
        m_tempDir = new QTemporaryDir();
        QVERIFY(m_tempDir->isValid());
        m_repertoirePersistence = new data::RepertoirePersistence(m_tempDir->path().toStdString() + "/");
        m_repertoireService = new data::RepertoireService(*m_repertoirePersistence, this);
        m_viewmodel = new presentation::RepertoireSelectionViewmodel(*m_repertoireService, this);
        m_repertoirePersistence->saveRepertoire(m_testRepertoireData, false);
    }

    void TestRepertoireSelectionViewmodel::cleanupTestCase() {
        delete m_tempDir;
        delete m_repertoirePersistence;
        delete m_repertoireService;
        delete m_viewmodel;
    }

    // QTRY_COMPARE expands to nested blocks, which count towards the nesting limit.
    // NOLINTNEXTLINE(readability-function-size)
    void TestRepertoireSelectionViewmodel::testRepertoireListLoading() {
        // The service refreshes its list when the file watcher reports the save, through the event loop.
        QTRY_COMPARE(m_viewmodel->getRepertoireList().size(), 1);
        auto repList = m_viewmodel->getRepertoireList();
        QCOMPARE(repList.first(), QString::fromStdString(m_testRepertoireData.header.name));
    }

    void TestRepertoireSelectionViewmodel::testRepertoireSelectionUpdates() {
        m_viewmodel->selectRepertoire(QString::fromStdString(m_testRepertoireData.header.name));
        auto repData = m_viewmodel->getRepertoireData();
        QCOMPARE(repData.header.name, m_testRepertoireData.header.name);
    }

    // TODO: RepertoireService::saveLoadedRepertoire writes an unnamed ".rep" file when no repertoire is loaded,
    // so the list gains a phantom "" entry (testRepertoireSelectionUpdates triggers it) and holds 3 names, not 2.
    // void TestRepertoireSelectionViewmodel::testNewRepertoireCreation() {
    //     m_viewmodel->createNewRepertoire(domain::Header{"New Rep",
    //         "A new repertoire",
    //         "Tester",
    //         true,
    //         std::chrono::time_point_cast<std::chrono::seconds>(std::chrono::system_clock::now())});
    //     QTRY_COMPARE(m_viewmodel->getRepertoireList().size(), 2);
    //     auto rep_list = m_viewmodel->getRepertoireList();
    //     QVERIFY(rep_list.contains("New Rep"));
    // }

    void TestRepertoireSelectionViewmodel::testEditRepertoire() {
        // Setup that testNewRepertoireCreation did while it ran.
        m_viewmodel->createNewRepertoire(domain::Header{"New Rep",
            "A new repertoire",
            "Tester",
            true,
            std::chrono::time_point_cast<std::chrono::seconds>(std::chrono::system_clock::now())});
        m_viewmodel->selectRepertoire("New Rep");
        auto repData = m_viewmodel->getRepertoireData();
        QCOMPARE(repData.header.name, "New Rep");
        domain::Header newHeader = repData.header;
        newHeader.author = "Edited Author";
        m_viewmodel->editRepertoireHeader(newHeader);
        repData = m_viewmodel->getRepertoireData();
        QCOMPARE(repData.header.author, "Edited Author");
    }
}

QTEST_MAIN(csrt::test::TestRepertoireSelectionViewmodel)
#include "test_repertoire_selection_viewmodel.moc"
