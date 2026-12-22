/**
 * @file
 * Tests for ui::QtFileDialogs, run offscreen, where Qt uses its own widget-based dialogs. Each
 * case drives the modal dialog or message box a method shows with a DialogDriver.
 */

#include <functional>
#include <optional>
#include <utility>
#include <QApplication>
#include <QDialog>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QMessageBox>
#include <QPushButton>
#include <QString>
#include <QStringList>
#include <QTemporaryDir>
#include <QTest>
#include <QTimer>

#include "mainwindow/file_dialogs.h"

using csrt::ui::QtFileDialogs;

namespace {
    /** How often a DialogDriver looks for a modal dialog, in milliseconds. */
    constexpr int DRIVER_INTERVAL_MS = 10;

    /**
     * How long a DialogDriver waits for the expected dialog, in milliseconds. A modal widget
     * still found after this is closed, and the driving counted as timed out.
     */
    constexpr int DRIVER_TIMEOUT_MS = 2000;

    /** What a DialogDriver saw while it ran. */
    struct DriverLog {
        int observations = 0;  ///< How many modal dialogs of the expected type it acted on.
        int unexpected = 0;    ///< How many other modal widgets it closed.
        bool timedOut = false; ///< Whether it closed a modal widget after DRIVER_TIMEOUT_MS.
    };

    /**
     * Acts on the first modal dialog of type @p Dialog shown while the driver exists, and closes
     * every other modal widget, so that a modal loop never blocks the test.
     *
     * Every DRIVER_INTERVAL_MS, for as long as the driver exists, it checks
     * QApplication::activeModalWidget(). The first @p Dialog found within DRIVER_TIMEOUT_MS is
     * counted as an observation and handed to the action. Any other modal widget, including a
     * nested one, or the expected dialog still open after the action, is counted as unexpected
     * and closed. After DRIVER_TIMEOUT_MS, any modal widget is closed and the log marked as timed
     * out.
     */
    template<typename Dialog>
    class DialogDriver {
    public:
        /** Called with the expected dialog; it records what it needs and closes the dialog. */
        using Action = std::function<void(Dialog *)>;

        /**
         * Starts looking for a modal @p Dialog.
         *
         * @param log Where the driver counts what it saw. It must outlive the driver.
         * @param action What to do with the expected dialog.
         */
        DialogDriver(DriverLog &log, Action action)
            : m_log(log),
              m_action(std::move(action)) {
            QObject::connect(&m_timer, &QTimer::timeout, &m_timer, [this] { tick(); });
            m_elapsed.start();
            m_timer.start(DRIVER_INTERVAL_MS);
        }

    private:
        /** Looks for a modal widget once, as the class describes. */
        void tick() {
            QWidget *modal = QApplication::activeModalWidget();
            if (modal == nullptr) {
                return;
            }
            if (m_elapsed.hasExpired(DRIVER_TIMEOUT_MS)) {
                m_log.timedOut = true;
                dismiss(modal);
                return;
            }
            auto *dialog = qobject_cast<Dialog *>(modal);
            if (dialog != nullptr && !m_acted) {
                m_acted = true;
                ++m_log.observations;
                m_action(dialog);
                return;
            }
            ++m_log.unexpected;
            dismiss(modal);
        }

        /** Rejects @p modal if it is a dialog, and closes it otherwise. */
        static void dismiss(QWidget *modal) {
            if (auto *dialog = qobject_cast<QDialog *>(modal)) {
                dialog->reject();
            } else {
                modal->close();
            }
        }

        DriverLog &m_log; ///< Where the driver counts what it saw.
        Action m_action;  ///< What to do with the expected dialog.
        /// Whether the action has been called.
        bool m_acted = false;
        /// Fires every DRIVER_INTERVAL_MS while the driver exists.
        QTimer m_timer;
        /// Measures how long the driver has looked.
        QElapsedTimer m_elapsed;
    };

    /** How a QFileDialog was configured when a DialogDriver found it. */
    struct FileDialogSetup {
        QFileDialog::AcceptMode acceptMode = QFileDialog::AcceptOpen; ///< Open or save.
        QStringList nameFilters;                                      ///< The filters offered.
        QString defaultSuffix; ///< The suffix added to a name typed without one.
    };

    /** How a QMessageBox was configured when a DialogDriver found it. */
    struct MessageBoxSetup {
        QMessageBox::Icon icon = QMessageBox::NoIcon; ///< The box's icon.
        QMessageBox::StandardButtons buttons;         ///< The standard buttons it shows.
        /// The standard button that is the default, or QMessageBox::NoButton.
        QMessageBox::StandardButton defaultButton = QMessageBox::NoButton;
        QString text; ///< The box's text.
        /// How the box interprets its text.
        Qt::TextFormat textFormat = Qt::AutoText;
    };

    /** Returns how @p box is configured. */
    MessageBoxSetup setupOf(const QMessageBox *box) {
        return {
            box->icon(),
            box->standardButtons(),
            box->standardButton(box->defaultButton()),
            box->text(),
            box->textFormat()};
    }

    /** Returns how @p dialog is configured. */
    FileDialogSetup setupOf(const QFileDialog *dialog) {
        return {dialog->acceptMode(), dialog->nameFilters(), dialog->defaultSuffix()};
    }

    /**
     * Returns @p path with its folder resolved to its canonical form, so that two spellings of
     * one file, such as a short and a long Windows name, compare equal. The file itself need
     * not exist; its folder must.
     */
    QString canonical(const QString &path) {
        const QFileInfo info(path);
        return info.absoluteDir().canonicalPath() + QLatin1Char('/') + info.fileName();
    }

    /**
     * Calls the QtFileDialogs chooser named @p chooser: `new`, `saveAs` or `open`.
     *
     * @returns the chooser's answer.
     */
    QString choose(QtFileDialogs &dialogs, const QString &chooser) {
        if (chooser == QStringLiteral("new")) {
            return dialogs.chooseNewPath(nullptr);
        }
        if (chooser == QStringLiteral("saveAs")) {
            return dialogs.chooseSaveAsPath(nullptr);
        }
        return dialogs.chooseOpenPath(nullptr);
    }
} // namespace

namespace csrt::test {
    /**
     * Tests of ui::QtFileDialogs: how each chooser configures its file dialog and what it
     * returns when the dialog is accepted or cancelled, how the discard question looks and
     * answers, and how an error is shown. Each case answers the dialog with a DialogDriver.
     */
    class TestQtFileDialogs : public QObject {
        Q_OBJECT
    private slots:
        void newPathAddsSuffix();
        void saveAsPathAddsSuffix();
        void openPathAcceptsExistingFile();
        void cancelReturnsEmpty_data();
        void cancelReturnsEmpty();
        void discardAnswers_data();
        void discardAnswers();
        void errorShowsMessage();
        void errorShowsMarkupAsPlainText();

    private:
        void verifySaveDialogAddsSuffix(const QString &chooser);
    };

    /**
     * New asks with a save dialog filtered to `.csrt` files, and a name chosen without a suffix
     * comes back with `.csrt` added.
     */
    void TestQtFileDialogs::newPathAddsSuffix() {
        verifySaveDialogAddsSuffix(QStringLiteral("new"));
    }

    /**
     * Save As asks with a save dialog filtered to `.csrt` files, and a name chosen without a
     * suffix comes back with `.csrt` added.
     */
    void TestQtFileDialogs::saveAsPathAddsSuffix() {
        verifySaveDialogAddsSuffix(QStringLiteral("saveAs"));
    }

    /**
     * Open asks with an open dialog that offers `.csrt` files and all files, with no default
     * suffix, and returns the existing file chosen.
     */
    void TestQtFileDialogs::openPathAcceptsExistingFile() {
        const QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString file = dir.filePath(QStringLiteral("r.csrt"));
        QFile created(file);
        QVERIFY(created.open(QIODevice::WriteOnly));
        created.close();
        QtFileDialogs dialogs;
        DriverLog log;
        std::optional<FileDialogSetup> setup;
        QString result;

        {
            DialogDriver<QFileDialog> driver(log, [&setup, &file](QFileDialog *dialog) {
                setup = setupOf(dialog);
                dialog->selectFile(file);
                // QFileDialog::accept() is protected; QDialog's is public and virtual.
                static_cast<QDialog *>(dialog)->accept();
            });
            result = dialogs.chooseOpenPath(nullptr);
        }

        QCOMPARE(log.observations, 1);
        QCOMPARE(log.unexpected, 0);
        QVERIFY(!log.timedOut);
        QCOMPARE(setup->acceptMode, QFileDialog::AcceptOpen);
        QCOMPARE(
            setup->nameFilters,
            (QStringList{QStringLiteral("Repertoires (*.csrt)"), QStringLiteral("All files (*)")}));
        QCOMPARE(setup->defaultSuffix, QString());
        QCOMPARE(canonical(result), canonical(file));
    }

    /** Rows: the three choosers. */
    void TestQtFileDialogs::cancelReturnsEmpty_data() {
        QTest::addColumn<QString>("chooser");
        QTest::newRow("new") << QStringLiteral("new");
        QTest::newRow("saveAs") << QStringLiteral("saveAs");
        QTest::newRow("open") << QStringLiteral("open");
    }

    /**
     * Each chooser returns an empty string when its dialog is cancelled, even with a file
     * selected: an existing file for Open, a new name for New and Save As.
     */
    void TestQtFileDialogs::cancelReturnsEmpty() {
        QFETCH(QString, chooser);
        const QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString existing = dir.filePath(QStringLiteral("r.csrt"));
        QFile created(existing);
        QVERIFY(created.open(QIODevice::WriteOnly));
        created.close();
        const QString selection = chooser == QStringLiteral("open") ?
                                      existing :
                                      dir.filePath(QStringLiteral("mine"));
        QtFileDialogs dialogs;
        DriverLog log;
        QStringList selectedWhenCancelled;
        QString result = QStringLiteral("not called");

        {
            DialogDriver<QFileDialog>
                driver(log, [&selection, &selectedWhenCancelled](QFileDialog *dialog) {
                    dialog->selectFile(selection);
                    selectedWhenCancelled = dialog->selectedFiles();
                    dialog->reject();
                });
            result = choose(dialogs, chooser);
        }

        QCOMPARE(log.observations, 1);
        QCOMPARE(log.unexpected, 0);
        QVERIFY(!log.timedOut);
        QVERIFY(!selectedWhenCancelled.isEmpty());
        QCOMPARE(result, QString());
    }

    /** Rows: the button clicked, and what confirmDiscard() should answer. */
    void TestQtFileDialogs::discardAnswers_data() {
        QTest::addColumn<QMessageBox::StandardButton>("button");
        QTest::addColumn<bool>("expected");
        QTest::newRow("discard") << QMessageBox::Discard << true;
        QTest::newRow("cancel") << QMessageBox::Cancel << false;
    }

    /**
     * The discard question is a warning box with Discard and Cancel, Cancel the default, and it
     * answers `true` only when Discard is clicked.
     */
    void TestQtFileDialogs::discardAnswers() {
        QFETCH(QMessageBox::StandardButton, button);
        QFETCH(bool, expected);
        QtFileDialogs dialogs;
        DriverLog log;
        std::optional<MessageBoxSetup> setup;
        bool result = !expected;

        {
            DialogDriver<QMessageBox> driver(log, [&setup, button](QMessageBox *box) {
                setup = setupOf(box);
                if (QAbstractButton *clicked = box->button(button)) {
                    clicked->click();
                } else {
                    box->reject();
                }
            });
            result = dialogs.confirmDiscard(nullptr);
        }

        QCOMPARE(log.observations, 1);
        QCOMPARE(log.unexpected, 0);
        QVERIFY(!log.timedOut);
        QCOMPARE(setup->icon, QMessageBox::Warning);
        QCOMPARE(setup->buttons, QMessageBox::Discard | QMessageBox::Cancel);
        QCOMPARE(setup->defaultButton, QMessageBox::Cancel);
        QCOMPARE(result, expected);
    }

    /** An error is shown in a critical message box with the given text. */
    void TestQtFileDialogs::errorShowsMessage() {
        QtFileDialogs dialogs;
        DriverLog log;
        std::optional<MessageBoxSetup> setup;

        {
            DialogDriver<QMessageBox> driver(log, [&setup](QMessageBox *box) {
                setup = setupOf(box);
                box->accept();
            });
            dialogs.showError(nullptr, QStringLiteral("Could not open x.csrt: bad json"));
        }

        QCOMPARE(log.observations, 1);
        QCOMPARE(log.unexpected, 0);
        QVERIFY(!log.timedOut);
        QCOMPARE(setup->text, QStringLiteral("Could not open x.csrt: bad json"));
        QCOMPARE(setup->icon, QMessageBox::Critical);
    }

    /**
     * An error whose text looks like markup, such as a value quoted from a damaged file, is shown
     * as plain text, exactly as given.
     */
    void TestQtFileDialogs::errorShowsMarkupAsPlainText() {
        const QString message = QStringLiteral(
            "Could not open x.csrt: colour \"<b>white</b>\" is not white or black");
        QtFileDialogs dialogs;
        DriverLog log;
        std::optional<MessageBoxSetup> setup;

        {
            DialogDriver<QMessageBox> driver(log, [&setup](QMessageBox *box) {
                setup = setupOf(box);
                box->accept();
            });
            dialogs.showError(nullptr, message);
        }

        QCOMPARE(log.observations, 1);
        QCOMPARE(log.unexpected, 0);
        QVERIFY(!log.timedOut);
        QCOMPARE(setup->text, message);
        QCOMPARE(setup->textFormat, Qt::PlainText);
    }

    /**
     * Checks that the chooser named @p chooser shows one save dialog filtered to
     * `Repertoires (*.csrt)` with default suffix `csrt`, and that choosing `mine` in a temporary
     * folder returns `mine.csrt` there.
     */
    void TestQtFileDialogs::verifySaveDialogAddsSuffix(const QString &chooser) {
        const QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString typed = dir.filePath(QStringLiteral("mine"));
        QtFileDialogs dialogs;
        DriverLog log;
        std::optional<FileDialogSetup> setup;
        QString result;

        {
            DialogDriver<QFileDialog> driver(log, [&setup, &typed](QFileDialog *dialog) {
                setup = setupOf(dialog);
                dialog->selectFile(typed);
                // QFileDialog::accept() is protected; QDialog's is public and virtual.
                static_cast<QDialog *>(dialog)->accept();
            });
            result = choose(dialogs, chooser);
        }

        QCOMPARE(log.observations, 1);
        QCOMPARE(log.unexpected, 0);
        QVERIFY(!log.timedOut);
        QCOMPARE(setup->acceptMode, QFileDialog::AcceptSave);
        QCOMPARE(setup->nameFilters, QStringList{QStringLiteral("Repertoires (*.csrt)")});
        QCOMPARE(setup->defaultSuffix, QStringLiteral("csrt"));
        QCOMPARE(canonical(result), canonical(dir.filePath(QStringLiteral("mine.csrt"))));
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestQtFileDialogs)
#include "test_qt_file_dialogs.moc"
