//
// Created by Lecka on 24/09/2025.
//

#ifndef CHESSREPO_REPERTOIRE_SELECTION_WIDGET_H
#define CHESSREPO_REPERTOIRE_SELECTION_WIDGET_H
#include <QCheckBox>
#include <QComboBox>
#include <QFrame>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>

#include "viewmodels/repertoire_selection_viewmodel.h"

namespace csrt::ui {
    class RepertoireSelectionWidget : public QFrame
    {
        Q_OBJECT
    public:
        explicit RepertoireSelectionWidget(
            presentation::RepertoireSelectionViewmodel *viewmodel,
            QWidget *parent = nullptr);

    private slots:
        void saveCurrentRepertoire() const;

    private:
        void initLayout();
        void initConnections();
        void editRepertoireHeader();
        void createNewRepertoire();
        presentation::RepertoireSelectionViewmodel *m_viewmodel;
        QComboBox *m_selectedRepertoireComboBox;
        QPushButton *m_loadRepBtn;
        QPushButton *m_deleteRepBtn;
        QPushButton *m_saveRepBtn;
        QPushButton *m_editRepHeadBtn;
        QPushButton *m_newRepBtn;
    };
} // namespace csrt::ui

#endif //CHESSREPO_REPERTOIRE_SELECTION_WIDGET_H