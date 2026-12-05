//
// Created by Lecka on 21/04/2025.
//

#include "createrepomodal.h"

#include <QPushButton>
#include <qdatetime.h>

namespace csrt::ui {
    RepertoireHeaderModal::RepertoireHeaderModal(QWidget *parent)
        : QDialog(parent),
          m_layout(this),
          m_nameEdit(this),
          m_descEdit(this),
          m_authEdit(this),
          m_forWhiteCheckBox(this),
          m_buttonBox({QDialogButtonBox::Ok | QDialogButtonBox::Cancel}, this) {
        setWindowTitle("Create New Repertoire");
        initUI();
    }

    RepertoireHeaderModal::RepertoireHeaderModal(const domain::Header &repHeader, QWidget *parent)
        : RepertoireHeaderModal(parent) {
        m_repHeader = repHeader;
        m_nameEdit.setText(QString::fromStdString(m_repHeader->name));
        m_nameEdit.setReadOnly(true);
        m_descEdit.setText(QString::fromStdString(m_repHeader->description));
        m_authEdit.setText(QString::fromStdString(m_repHeader->author));
        m_forWhiteCheckBox.setChecked(m_repHeader->forWhite);
        validateForm();
    }

    void RepertoireHeaderModal::validateForm() const {
        m_buttonBox.button(QDialogButtonBox::Ok)
            ->setEnabled(!m_nameEdit.text().trimmed().isEmpty());
    }

    void RepertoireHeaderModal::initUI() {
        const auto confirmBtn = m_buttonBox.button(QDialogButtonBox::Ok);
        confirmBtn->setText("Save");
        confirmBtn->setEnabled(false);
        confirmBtn->setDefault(true);

        m_nameEdit.setPlaceholderText("Required");
        m_forWhiteCheckBox.setChecked(true);

        m_layout.addRow("Name:", &m_nameEdit);
        m_layout.addRow("Description:", &m_descEdit);
        m_layout.addRow("Author:", &m_authEdit);
        m_layout.addRow("For White:", &m_forWhiteCheckBox);
        m_layout.addRow(&m_buttonBox);

        connect(&m_nameEdit, &QLineEdit::textChanged, this, &RepertoireHeaderModal::validateForm);
        connect(&m_buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
        connect(&m_buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
    }

    domain::Header RepertoireHeaderModal::header() const {
        return domain::Header{
            m_nameEdit.text().toStdString(),
            m_descEdit.toPlainText().toStdString(),
            m_authEdit.text().toStdString(),
            m_forWhiteCheckBox.isChecked(),
            m_repHeader ?
                m_repHeader->createdAt :
                std::chrono::time_point<std::chrono::system_clock, std::chrono::seconds>(
                    std::chrono::sys_seconds::duration{QDateTime::currentSecsSinceEpoch()}),
        };
    }
} // namespace csrt::ui
