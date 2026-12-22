#include "file_dialogs.h"

#include <QFileDialog>
#include <QMessageBox>
#include <QObject>

namespace csrt::ui {
    namespace {
        /** The name filter for repertoire files. */
        QString repertoireFilter() {
            return QObject::tr("Repertoires (*.csrt)");
        }

        /** Shows @p dialog and returns the file chosen, or an empty string if it was cancelled. */
        QString chosenFile(QFileDialog &dialog) {
            if (dialog.exec() != QDialog::Accepted) {
                return {};
            }
            return dialog.selectedFiles().value(0);
        }

        /**
         * Asks for a `.csrt` file to write with a save dialog titled @p caption, owned by
         * @p parent.
         */
        QString askForFileToWrite(QWidget *parent, const QString &caption) {
            QFileDialog dialog(parent, caption);
            dialog.setAcceptMode(QFileDialog::AcceptSave);
            dialog.setNameFilter(repertoireFilter());
            dialog.setDefaultSuffix(QStringLiteral("csrt"));
            return chosenFile(dialog);
        }
    } // namespace

    QString QtFileDialogs::chooseNewPath(QWidget *parent) {
        return askForFileToWrite(parent, QObject::tr("New Repertoire"));
    }

    QString QtFileDialogs::chooseOpenPath(QWidget *parent) {
        QFileDialog dialog(parent, QObject::tr("Open Repertoire"));
        dialog.setAcceptMode(QFileDialog::AcceptOpen);
        dialog.setFileMode(QFileDialog::ExistingFile);
        dialog.setNameFilters({repertoireFilter(), QObject::tr("All files (*)")});
        return chosenFile(dialog);
    }

    QString QtFileDialogs::chooseSaveAsPath(QWidget *parent) {
        return askForFileToWrite(parent, QObject::tr("Save Repertoire As"));
    }

    bool QtFileDialogs::confirmDiscard(QWidget *parent) {
        QMessageBox
            box(QMessageBox::Warning,
                QObject::tr("Unsaved Changes"),
                QObject::tr("The repertoire has unsaved changes. Discard them?"),
                QMessageBox::Discard | QMessageBox::Cancel,
                parent);
        box.setDefaultButton(QMessageBox::Cancel);
        box.exec();
        return box.clickedButton() == box.button(QMessageBox::Discard);
    }

    void QtFileDialogs::showError(QWidget *parent, const QString &message) {
        QMessageBox box(parent);
        box.setIcon(QMessageBox::Critical);
        box.setWindowTitle(QObject::tr("Error"));
        // The message may quote text read from a damaged file, which must not render as markup.
        box.setTextFormat(Qt::PlainText);
        box.setText(message);
        box.setStandardButtons(QMessageBox::Ok);
        box.exec();
    }
} // namespace csrt::ui
