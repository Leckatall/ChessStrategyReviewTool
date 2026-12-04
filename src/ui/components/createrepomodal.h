//
// Created by Lecka on 21/04/2025.
//

#ifndef CREATEREPOMODAL_H
#define CREATEREPOMODAL_H

#include <QCheckBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QTextEdit>

#include "repertoire/repertoire.h"

namespace csrt::ui {
    class RepertoireHeaderModal : public QDialog
    {
        Q_OBJECT
        // TODO: Don't allow creation of repos with names that already exist
    public:
        explicit RepertoireHeaderModal(QWidget *parent = nullptr);
        explicit RepertoireHeaderModal(const domain::Header &repHeader, QWidget *parent = nullptr);

        [[nodiscard]] domain::Header header() const;

    private slots:
        void validateForm() const;

    private:
        void initUI();

        std::optional<domain::Header> m_repHeader;
        QFormLayout m_layout;
        QLineEdit m_nameEdit;
        QTextEdit m_descEdit;
        QLineEdit m_authEdit;
        QCheckBox m_forWhiteCheckBox;
        QDialogButtonBox m_buttonBox;
    };
} // namespace csrt::ui

#endif //CREATEREPOMODAL_H
