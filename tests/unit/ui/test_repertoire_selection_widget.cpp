//
// Created by Lecka on 25/09/2025.
//

#include <QtTest/QtTest>

#include "compound_widgets/repertoire_selection_widget.h"


class TestRepertoireSelectionWidget : public QObject {
    Q_OBJECT

private:
    csrt::domain::RepertoireData testRepertoireData;
    QTemporaryDir *temp_dir;
    // DEPRECATED: a UI test builds data-layer classes, but UI depends only on presentation (ADR-0001 debt).
    csrt::data::RepertoirePersistence* m_repertoirePersistence;
    csrt::data::RepertoireService *m_repertoireService;
    csrt::presentation::RepertoireSelectionViewmodel* m_viewmodel;
    csrt::ui::RepertoireSelectionWidget *m_widget;

private slots:
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();

    void testLoadRepertoireList();


};
