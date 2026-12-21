/**
 * @file
 * Tests for ui::MainWindow: its File menu, window title, close guard and board orientation. Each
 * case builds a Fixture: a shown window on real application-layer objects and view models, over
 * a test::FakeOpeningExplorer, a test::FakeRepertoireRepository and fake file dialogs.
 */

#include <cstddef>
#include <deque>
#include <functional>
#include <vector>
#include <QAction>
#include <QImage>
#include <QMenu>
#include <QMenuBar>
#include <QPointF>
#include <QString>
#include <QStringList>
#include <QTest>
#include <QWidget>

#include "board/board_graphics_view.h"
#include "board/board_vm.h"
#include "explorer/explorer_vm.h"
#include "mainwindow/file_dialogs.h"
#include "mainwindow/main_window.h"
#include "notation/arrow.h"
#include "notation/colour.h"
#include "notation/uci_move.h"
#include "ports/repertoire_repository.h"
#include "repertoire/repertoire.h"
#include "repertoire/repertoire_file_vm.h"
#include "session/explorer_session.h"
#include "session/session.h"
#include "session/session_repertoire.h"
#include "support/fake_opening_explorer.h"
#include "support/fake_repertoire_repository.h"
#include "support/owner_snapshot.h"
#include "support/positions.h"
#include "support/repertoires.h"
#include "support/squares.h"
#include "support/working_copies.h"
#include "usecases/explore_position.h"
#include "usecases/manage_repertoire_file.h"
#include "usecases/play_on_board.h"

using csrt::application::ExplorePosition;
using csrt::application::ExplorerSession;
using csrt::application::LoadedRepertoire;
using csrt::application::ManageRepertoireFile;
using csrt::application::PlayOnBoard;
using csrt::application::RepertoireError;
using csrt::application::Session;
using csrt::application::SessionRepertoire;
using csrt::domain::Arrow;
using csrt::domain::Colour;
using csrt::domain::Repertoire;
using csrt::domain::Square;
using csrt::domain::UCIMove;
using csrt::presentation::BoardViewModel;
using csrt::presentation::ExplorerViewModel;
using csrt::presentation::RepertoireFileViewModel;
using csrt::test::changedAgainRepertoire;
using csrt::test::changedRepertoire;
using csrt::test::FakeOpeningExplorer;
using csrt::test::FakeRepertoireRepository;
using csrt::test::openClean;
using csrt::test::openUnsaved;
using csrt::test::OwnerSnapshot;
using csrt::test::populatedRepertoire;
using csrt::test::snapshotOf;
using csrt::ui::BoardGraphicsView;
using csrt::ui::FileDialogs;
using csrt::ui::MainWindow;

namespace {
    /**
     * File dialogs that answer from queues a case fills, and record every call. Each chooser
     * answers from its own queue, an empty string (cancelled) once the queue is empty;
     * confirmDiscard() answers from its queue, `false` once it is empty.
     */
    class FakeFileDialogs : public FileDialogs {
    public:
        /** Records the call and answers from newPaths. */
        QString chooseNewPath(QWidget * /*parent*/) override {
            calls.append(QStringLiteral("chooseNewPath"));
            return next(newPaths);
        }

        /** Records the call and answers from openPaths. */
        QString chooseOpenPath(QWidget * /*parent*/) override {
            calls.append(QStringLiteral("chooseOpenPath"));
            return next(openPaths);
        }

        /** Records the call and answers from saveAsPaths. */
        QString chooseSaveAsPath(QWidget * /*parent*/) override {
            calls.append(QStringLiteral("chooseSaveAsPath"));
            return next(saveAsPaths);
        }

        /** Records the call, runs onConfirm if it is set, then answers from confirmAnswers. */
        bool confirmDiscard(QWidget * /*parent*/) override {
            calls.append(QStringLiteral("confirmDiscard"));
            if (onConfirm) {
                onConfirm();
            }
            if (confirmAnswers.empty()) {
                return false;
            }
            const bool answer = confirmAnswers.front();
            confirmAnswers.pop_front();
            return answer;
        }

        /** Records the call and appends @p message to errors. */
        void showError(QWidget * /*parent*/, const QString &message) override {
            calls.append(QStringLiteral("showError"));
            errors.append(message);
        }

        /// The answers chooseNewPath() gives, oldest first.
        std::deque<QString> newPaths;
        /// The answers chooseOpenPath() gives, oldest first.
        std::deque<QString> openPaths;
        /// The answers chooseSaveAsPath() gives, oldest first.
        std::deque<QString> saveAsPaths;
        /// The answers confirmDiscard() gives, oldest first.
        std::deque<bool> confirmAnswers;
        /// Run inside confirmDiscard() before it answers, when set.
        std::function<void()> onConfirm;
        /// The name of every method called, oldest first.
        QStringList calls;
        /// Every message passed to showError(), oldest first.
        QStringList errors;

    private:
        /** Removes and returns the first path in @p queue, or an empty string if it is empty. */
        static QString next(std::deque<QString> &queue) {
            if (queue.empty()) {
                return {};
            }
            QString path = queue.front();
            queue.pop_front();
            return path;
        }
    };

    /**
     * Makes @p explorer answer every request with startPosition() at once.
     *
     * @returns @p explorer.
     */
    FakeOpeningExplorer &answeringAtOnce(FakeOpeningExplorer &explorer) {
        explorer.immediateReply = csrt::test::startPosition();
        return explorer;
    }

    /**
     * A shown main window on real application-layer objects and view models, each declared after
     * the ones it uses so that it is destroyed first. The explorer answers every request at once.
     */
    struct Fixture {
        /// Answers every request with startPosition() at once.
        FakeOpeningExplorer explorer;
        /// The repository the owner and the file use case read and write through.
        FakeRepertoireRepository fake;
        /// Owns the board position and the arrows.
        Session session;
        /// Keeps the explorer's replies.
        ExplorerSession results{answeringAtOnce(explorer)};
        /// The owner of the working copy, writing through #fake.
        SessionRepertoire owner{fake};
        /// Follows #session's position through #results.
        ExplorePosition explorePosition{session, results};
        /// The use case the board view model plays through.
        PlayOnBoard play{session};
        /// The file use case, coordinating #owner, #session and #fake.
        ManageRepertoireFile files{owner, session, fake};
        /// The board view model the window's board shows.
        BoardViewModel board{play};
        /// The explorer view model the window's explorer shows.
        ExplorerViewModel explorerVm{explorePosition};
        /// The view model behind the window's File menu and title.
        RepertoireFileViewModel fileVm{files};
        /// The dialogs the window asks for paths and decisions.
        FakeFileDialogs dialogs;
        /// The window under test.
        MainWindow window{&board, &explorerVm, &fileVm, dialogs};

        /** Shows the window and waits until it is exposed. */
        Fixture() {
            window.show();
            static_cast<void>(QTest::qWaitForWindowExposed(&window));
        }

        /** Returns the window's action with object name @p name, or null if there is none. */
        [[nodiscard]] QAction *action(const QString &name) const {
            return window.findChild<QAction *>(name);
        }

        /** Returns the window's board view, or null if there is none. */
        [[nodiscard]] BoardGraphicsView *boardView() const {
            return window.findChild<BoardGraphicsView *>();
        }

        /** Moves the board: plays e2–e4 and draws an arrow from e7 to e5. */
        void moveBoard() {
            play.playMove(csrt::test::E2, csrt::test::E4);
            play.drawArrow(Arrow{csrt::test::E7, csrt::test::E5});
        }
    };

    /**
     * A board view on its own view model, use case and session at the starting position, to
     * compare a window's board with.
     */
    struct ReferenceBoard {
        Session session;                ///< Stays at the starting position.
        PlayOnBoard play{session};      ///< The use case #board plays through.
        BoardViewModel board{play};     ///< The view model #view shows.
        BoardGraphicsView view{&board}; ///< The reference view.

        /**
         * Gives the view @p size, flips it if @p flipped is `true`, shows it and waits until it
         * is exposed.
         */
        ReferenceBoard(const QSize size, const bool flipped) {
            view.resize(size);
            if (flipped) {
                view.flip();
            }
            view.show();
            static_cast<void>(QTest::qWaitForWindowExposed(&view));
        }
    };

    /**
     * Records every square a board view reports clicked while the recorder exists. Declared
     * after the view's owner, it is destroyed first, which ends the recording.
     */
    class ClickRecorder : public QObject {
        Q_OBJECT

    public:
        /** Starts recording the squares @p view reports with BoardGraphicsView::squareClicked(). */
        explicit ClickRecorder(BoardGraphicsView *view) {
            connect(view, &BoardGraphicsView::squareClicked, this, [this](const Square &square) {
                squares.push_back(square);
            });
        }

        /// Every square reported, oldest first.
        std::vector<Square> squares;
    };

    /** Returns the moves @p session has played, oldest first, as UCI text Qt Test can print. */
    QStringList historyOf(const Session &session) {
        QStringList moves;
        for (const UCIMove &move : session.board().history()) {
            moves.append(QString::fromStdString(move.value()));
        }
        return moves;
    }

    /** Returns whether the only arrow on @p session's position is the one from e7 to e5. */
    bool holdsOnlyE7E5Arrow(const Session &session) {
        return session.arrows() == std::vector<Arrow>{Arrow{csrt::test::E7, csrt::test::E5}};
    }

    /** Returns @p menu's actions in order, leaving out separators. */
    QList<QAction *> entriesOf(const QMenu *menu) {
        QList<QAction *> entries;
        const QList<QAction *> actions = menu->actions();
        for (QAction *action : actions) {
            if (!action->isSeparator()) {
                entries.append(action);
            }
        }
        return entries;
    }

    /** Returns the text of each of @p actions, in order, without mnemonic markers (`&`). */
    QStringList plainLabels(const QList<QAction *> &actions) {
        QStringList labels;
        for (const QAction *action : actions) {
            labels.append(QString(action->text()).remove(QLatin1Char('&')));
        }
        return labels;
    }

    /** Puts @p path at the back of the queue of @p dialogs' chooser named @p chooser. */
    void queuePath(FakeFileDialogs &dialogs, const QString &chooser, const QString &path) {
        if (chooser == QStringLiteral("chooseNewPath")) {
            dialogs.newPaths.push_back(path);
        } else if (chooser == QStringLiteral("chooseOpenPath")) {
            dialogs.openPaths.push_back(path);
        } else {
            dialogs.saveAsPaths.push_back(path);
        }
    }

    /**
     * Prepares @p f for the row tagged @p tag of a case run over the file commands: `open`
     * stores populatedRepertoire() for White at `p.csrt`, `saveAs` opens a clean working copy at
     * `a.csrt`, and the New rows need nothing.
     */
    void prepareCommandRow(Fixture &f, const QString &tag) {
        if (tag == QStringLiteral("open")) {
            f.fake.files[QStringLiteral("p.csrt")] =
                LoadedRepertoire{populatedRepertoire(Colour::White), false};
        } else if (tag == QStringLiteral("saveAs")) {
            openClean(f.fake, f.owner, QStringLiteral("a.csrt"));
        }
    }

    /**
     * Returns the repertoire the row tagged @p tag leaves open: an empty one of the row's colour
     * for `newWhite` and `newBlack`, otherwise populatedRepertoire() for White.
     */
    Repertoire expectedWorkingCopy(const QString &tag) {
        if (tag == QStringLiteral("newWhite")) {
            return Repertoire{Colour::White, {}};
        }
        if (tag == QStringLiteral("newBlack")) {
            return Repertoire{Colour::Black, {}};
        }
        return populatedRepertoire(Colour::White);
    }

    /**
     * Adds the five guarded routes as rows, each with the action it triggers (empty for
     * `window`, which closes the window) and the chooser it asks first (empty if none).
     */
    void addGuardedRoutes() {
        QTest::addColumn<QString>("actionName");
        QTest::addColumn<QString>("chooser");
        QTest::newRow("new") << QStringLiteral("newBlackAction") << QStringLiteral("chooseNewPath");
        QTest::newRow("open") << QStringLiteral("openAction") << QStringLiteral("chooseOpenPath");
        QTest::newRow("close") << QStringLiteral("closeAction") << QString();
        QTest::newRow("exit") << QStringLiteral("exitAction") << QString();
        QTest::newRow("window") << QString() << QString();
    }

    /** The state of the working copy a guarded route starts from. */
    enum class WorkingCopy {
        Unsaved, ///< Opened with openUnsaved().
        Clean    ///< Opened with openClean().
    };

    /**
     * Opens a working copy at `a.csrt` in @p f as @p state says, moves the board, and prepares
     * the guarded route tagged @p tag: `new` queues `n.csrt` for chooseNewPath(), and `open`
     * stores populatedRepertoire() for White at `p.csrt` and queues it for chooseOpenPath().
     */
    void prepareGuardedRoute(
        Fixture &f,
        const QString &tag,
        const WorkingCopy state = WorkingCopy::Unsaved) {
        if (state == WorkingCopy::Unsaved) {
            openUnsaved(f.fake, f.owner, QStringLiteral("a.csrt"));
        } else {
            openClean(f.fake, f.owner, QStringLiteral("a.csrt"));
        }
        f.moveBoard();
        if (tag == QStringLiteral("new")) {
            f.dialogs.newPaths.push_back(QStringLiteral("n.csrt"));
        } else if (tag == QStringLiteral("open")) {
            f.fake.files[QStringLiteral("p.csrt")] =
                LoadedRepertoire{populatedRepertoire(Colour::White), false};
            f.dialogs.openPaths.push_back(QStringLiteral("p.csrt"));
        }
    }

    /**
     * Runs a guarded route: triggers @p command, or closes @p f's window when @p command is
     * null.
     *
     * @param f The fixture whose window runs the route.
     * @param command The action to trigger, or null for the `window` route.
     * @returns what QWidget::close() returned for the `window` route; otherwise `true`.
     */
    bool runGuardedRoute(Fixture &f, QAction *command) {
        if (command == nullptr) {
            return f.window.close();
        }
        command->trigger();
        return true;
    }

    /** Returns @p chooser followed by `confirmDiscard`, or only `confirmDiscard` if it is empty. */
    QStringList choiceThenConfirm(const QString &chooser) {
        QStringList calls;
        if (!chooser.isEmpty()) {
            calls.append(chooser);
        }
        calls.append(QStringLiteral("confirmDiscard"));
        return calls;
    }

    /**
     * Prepares @p f for the row tagged @p tag of failuresShowErrors(): `open` makes `bad.csrt`
     * fail to load as Invalid with detail `bad json`, `newer` stores a newer-format file at
     * `n.csrt`, and `saveAs` opens a clean working copy at `a.csrt` and makes `b.csrt`
     * unwritable.
     */
    void prepareFailureRow(Fixture &f, const QString &tag) {
        if (tag == QStringLiteral("open")) {
            f.fake.loadErrors[QStringLiteral("bad.csrt")] =
                RepertoireError{RepertoireError::Kind::Invalid, QStringLiteral("bad json")};
        } else if (tag == QStringLiteral("newer")) {
            f.fake.files[QStringLiteral("n.csrt")] =
                LoadedRepertoire{populatedRepertoire(Colour::White), true};
        } else {
            openClean(f.fake, f.owner, QStringLiteral("a.csrt"));
            f.fake.unwritable.insert(QStringLiteral("b.csrt"));
        }
    }

    /** Returns the first menu @p action has been added to, or null if it is in none. */
    QMenu *menuHolding(const QAction *action) {
        const QObjectList objects = action->associatedObjects();
        for (QObject *object : objects) {
            if (auto *menu = qobject_cast<QMenu *>(object)) {
                return menu;
            }
        }
        return nullptr;
    }

    /** Returns @p menu's title without its mnemonic markers (`&`), or an empty string if null. */
    QString plainTitle(const QMenu *menu) {
        return menu ? QString(menu->title()).remove(QLatin1Char('&')) : QString();
    }
} // namespace

namespace csrt::test {
    /**
     * Tests of ui::MainWindow. Each window runs offscreen on a real application::Session,
     * application::SessionRepertoire and application::ManageRepertoireFile, with fake file
     * dialogs.
     */
    class TestMainWindow : public QObject {
        Q_OBJECT
    private slots:
        void constructsWithFileViewModel();
        void fileMenuHasCommands();
        void availabilityFollowsState();
        void commandsRunThroughDialogs_data();
        void commandsRunThroughDialogs();
        void cancelledDialogsChangeNothing_data();
        void cancelledDialogsChangeNothing();
        void failuresShowErrors_data();
        void failuresShowErrors();
        void closeAndExitTakeEffect_data();
        void closeAndExitTakeEffect();
        void titleFollowsFile();
        void declineKeepsEverything_data();
        void declineKeepsEverything();
        void confirmProceeds_data();
        void confirmProceeds();
        void renewedConfirmationAsksAgain();
        void confirmedFailureShowsError();
        void cleanRoutesDoNotAsk_data();
        void cleanRoutesDoNotAsk();
        void refusedOpenDoesNotAsk();
        void openedColourTurnsBoard_data();
        void openedColourTurnsBoard();
        void matchingSideStaysPut_data();
        void matchingSideStaysPut();
        void otherCommandsKeepOrientation_data();
        void otherCommandsKeepOrientation();

    private:
        void verifyRouteTookEffect(const Fixture &f, const QString &tag);
    };

    /** The window takes the file view model and dialogs, and shows the application's name. */
    void TestMainWindow::constructsWithFileViewModel() {
        Fixture f;

        QCOMPARE(f.window.windowTitle(), QStringLiteral("Chess Strategy Review Tool"));
        QVERIFY(f.window.isVisible());
    }

    /**
     * The File menu holds, in order and with these labels, a `New` submenu with `White` and
     * `Black`, then `Open...`, `Save As...`, `Close` and `Exit`; with nothing open, Save As and
     * Close are disabled and the other four enabled.
     */
    void TestMainWindow::fileMenuHasCommands() {
        Fixture f;
        auto *newWhite = f.window.findChild<QAction *>(QStringLiteral("newWhiteAction"));
        QVERIFY(newWhite);
        auto *newBlack = f.window.findChild<QAction *>(QStringLiteral("newBlackAction"));
        QVERIFY(newBlack);
        auto *open = f.window.findChild<QAction *>(QStringLiteral("openAction"));
        QVERIFY(open);
        auto *saveAs = f.window.findChild<QAction *>(QStringLiteral("saveAsAction"));
        QVERIFY(saveAs);
        auto *close = f.window.findChild<QAction *>(QStringLiteral("closeAction"));
        QVERIFY(close);
        auto *exit = f.window.findChild<QAction *>(QStringLiteral("exitAction"));
        QVERIFY(exit);

        QMenu *newMenu = menuHolding(newWhite);
        QVERIFY(newMenu);
        QMenu *fileMenu = menuHolding(newMenu->menuAction());
        QVERIFY(fileMenu);
        QCOMPARE(newWhite->text(), QStringLiteral("White"));
        QCOMPARE(newBlack->text(), QStringLiteral("Black"));
        QCOMPARE(plainTitle(newMenu), QStringLiteral("New"));
        QCOMPARE(menuHolding(newBlack), newMenu);
        QCOMPARE(plainTitle(fileMenu), QStringLiteral("File"));
        QVERIFY(f.window.menuBar()->actions().contains(fileMenu->menuAction()));
        QCOMPARE(entriesOf(newMenu), (QList<QAction *>{newWhite, newBlack}));
        QCOMPARE(
            entriesOf(fileMenu),
            (QList<QAction *>{newMenu->menuAction(), open, saveAs, close, exit}));
        QCOMPARE(
            plainLabels(entriesOf(fileMenu)),
            (QStringList{
                QStringLiteral("New"),
                QStringLiteral("Open..."),
                QStringLiteral("Save As..."),
                QStringLiteral("Close"),
                QStringLiteral("Exit")}));
        QVERIFY(!saveAs->isEnabled());
        QVERIFY(!close->isEnabled());
        QVERIFY(newWhite->isEnabled());
        QVERIFY(newBlack->isEnabled());
        QVERIFY(open->isEnabled());
        QVERIFY(exit->isEnabled());
    }

    /** Save As and Close are enabled while a repertoire is open, and disabled once it closes. */
    void TestMainWindow::availabilityFollowsState() {
        Fixture f;
        auto *saveAs = f.window.findChild<QAction *>(QStringLiteral("saveAsAction"));
        QVERIFY(saveAs);
        auto *close = f.window.findChild<QAction *>(QStringLiteral("closeAction"));
        QVERIFY(close);

        openClean(f.fake, f.owner, QStringLiteral("a.csrt"));

        QVERIFY(saveAs->isEnabled());
        QVERIFY(close->isEnabled());

        f.owner.close();

        QVERIFY(!saveAs->isEnabled());
        QVERIFY(!close->isEnabled());
    }

    /** Rows: each command that asks for a path, with its action, its chooser and the path given. */
    void TestMainWindow::commandsRunThroughDialogs_data() {
        QTest::addColumn<QString>("actionName");
        QTest::addColumn<QString>("chooser");
        QTest::addColumn<QString>("path");
        QTest::newRow("newWhite") << QStringLiteral("newWhiteAction")
                                  << QStringLiteral("chooseNewPath") << QStringLiteral("w.csrt");
        QTest::newRow("newBlack") << QStringLiteral("newBlackAction")
                                  << QStringLiteral("chooseNewPath") << QStringLiteral("b.csrt");
        QTest::newRow("open") << QStringLiteral("openAction") << QStringLiteral("chooseOpenPath")
                              << QStringLiteral("p.csrt");
        QTest::newRow("saveAs") << QStringLiteral("saveAsAction")
                                << QStringLiteral("chooseSaveAsPath")
                                << QStringLiteral("copy.csrt");
    }

    /**
     * New, Open and Save As ask their chooser and only it, then leave the repertoire open at the
     * chosen path, holding there an empty repertoire of the New colour, the opened file or the
     * copy, with no error shown. Open reads a stored White repertoire; Save As copies a clean
     * one.
     */
    void TestMainWindow::commandsRunThroughDialogs() {
        QFETCH(QString, actionName);
        QFETCH(QString, chooser);
        QFETCH(QString, path);
        const QString tag = QString::fromLatin1(QTest::currentDataTag());
        Fixture f;
        QAction *command = f.action(actionName);
        QVERIFY(command);
        prepareCommandRow(f, tag);
        queuePath(f.dialogs, chooser, path);
        const Repertoire expected = expectedWorkingCopy(tag);

        command->trigger();

        QCOMPARE(f.dialogs.calls, QStringList{chooser});
        QVERIFY(f.owner.isOpen());
        QCOMPARE(f.owner.activePath(), path);
        QVERIFY(f.owner.repertoire() == expected);
        const auto stored = f.fake.load(path);
        QVERIFY(stored.has_value());
        QVERIFY(stored->repertoire == expected);
        QCOMPARE(f.dialogs.errors, QStringList{});
    }

    /** Rows: each command whose chooser can be cancelled, with its action and chooser. */
    void TestMainWindow::cancelledDialogsChangeNothing_data() {
        QTest::addColumn<QString>("actionName");
        QTest::addColumn<QString>("chooser");
        QTest::newRow("newWhite") << QStringLiteral("newWhiteAction")
                                  << QStringLiteral("chooseNewPath");
        QTest::newRow("open") << QStringLiteral("openAction") << QStringLiteral("chooseOpenPath");
        QTest::newRow("saveAs") << QStringLiteral("saveAsAction")
                                << QStringLiteral("chooseSaveAsPath");
    }

    /**
     * Cancelling a chooser while the working copy is unsaved asks nothing more, reads and writes
     * nothing, and leaves the working copy, the board's e2e4 move, its arrow and the flipped
     * orientation as they were.
     */
    void TestMainWindow::cancelledDialogsChangeNothing() {
        QFETCH(QString, actionName);
        QFETCH(QString, chooser);
        Fixture f;
        QAction *command = f.action(actionName);
        QVERIFY(command);
        BoardGraphicsView *boardView = f.boardView();
        QVERIFY(boardView);
        openUnsaved(f.fake, f.owner, QStringLiteral("a.csrt"));
        f.moveBoard();
        boardView->flip();
        const OwnerSnapshot before = snapshotOf(f.owner, f.fake);

        command->trigger();

        QCOMPARE(f.dialogs.calls, QStringList{chooser});
        QVERIFY(f.fake.loads.empty());
        QVERIFY(f.fake.saves.empty());
        QVERIFY(snapshotOf(f.owner, f.fake) == before);
        QCOMPARE(historyOf(f.session), QStringList{QStringLiteral("e2e4")});
        QVERIFY(holdsOnlyE7E5Arrow(f.session));
        QVERIFY(boardView->isFlipped());
    }

    /**
     * Rows: each refused or failed command, with its action, its chooser, the path given, the
     * error it shows and how many saves it attempts.
     */
    void TestMainWindow::failuresShowErrors_data() {
        QTest::addColumn<QString>("actionName");
        QTest::addColumn<QString>("chooser");
        QTest::addColumn<QString>("path");
        QTest::addColumn<QString>("message");
        QTest::addColumn<int>("savesAdded");
        QTest::newRow("open") << QStringLiteral("openAction") << QStringLiteral("chooseOpenPath")
                              << QStringLiteral("bad.csrt")
                              << QStringLiteral("Could not open bad.csrt: bad json") << 0;
        QTest::newRow("newer")
            << QStringLiteral("openAction") << QStringLiteral("chooseOpenPath")
            << QStringLiteral("n.csrt")
            << QStringLiteral(
                   "Could not open n.csrt: it was written by a newer version of Chess Strategy "
                   "Review Tool.")
            << 0;
        QTest::newRow("saveAs") << QStringLiteral("saveAsAction")
                                << QStringLiteral("chooseSaveAsPath") << QStringLiteral("b.csrt")
                                << QStringLiteral("Could not save b.csrt: disk full") << 1;
    }

    /**
     * An Open refused as invalid or newer-format, and a Save As whose write fails, show the
     * error naming the path and cause, ask no discard question, and leave the working copy, the
     * board's e2e4 move, its e7–e5 arrow and its flipped orientation, the opposite of the newer
     * file's White, as they were; only the failed save is counted.
     */
    void TestMainWindow::failuresShowErrors() {
        QFETCH(QString, actionName);
        QFETCH(QString, chooser);
        QFETCH(QString, path);
        QFETCH(QString, message);
        QFETCH(int, savesAdded);
        Fixture f;
        QAction *command = f.action(actionName);
        QVERIFY(command);
        BoardGraphicsView *boardView = f.boardView();
        QVERIFY(boardView);
        prepareFailureRow(f, QString::fromLatin1(QTest::currentDataTag()));
        queuePath(f.dialogs, chooser, path);
        f.moveBoard();
        boardView->flip();
        OwnerSnapshot expected = snapshotOf(f.owner, f.fake);
        expected.saves += static_cast<std::size_t>(savesAdded);

        command->trigger();

        QCOMPARE(f.dialogs.errors, QStringList{message});
        QVERIFY(!f.dialogs.calls.contains(QStringLiteral("confirmDiscard")));
        QVERIFY(snapshotOf(f.owner, f.fake) == expected);
        QCOMPARE(historyOf(f.session), QStringList{QStringLiteral("e2e4")});
        QVERIFY(holdsOnlyE7E5Arrow(f.session));
        QVERIFY(boardView->isFlipped());
    }

    /** Rows: Close and Exit, each with its action. */
    void TestMainWindow::closeAndExitTakeEffect_data() {
        QTest::addColumn<QString>("actionName");
        QTest::newRow("close") << QStringLiteral("closeAction");
        QTest::newRow("exit") << QStringLiteral("exitAction");
    }

    /**
     * With a clean working copy, Close closes it without asking, leaving the window open with
     * Save As and Close disabled, and Exit closes the window without asking.
     */
    void TestMainWindow::closeAndExitTakeEffect() {
        QFETCH(QString, actionName);
        Fixture f;
        QAction *command = f.action(actionName);
        QVERIFY(command);
        QAction *saveAs = f.action(QStringLiteral("saveAsAction"));
        QVERIFY(saveAs);
        QAction *close = f.action(QStringLiteral("closeAction"));
        QVERIFY(close);
        openClean(f.fake, f.owner, QStringLiteral("a.csrt"));

        command->trigger();

        if (QTest::currentDataTag() == QByteArrayView("close")) {
            QVERIFY(!f.owner.isOpen());
            QVERIFY(f.window.isVisible());
            QVERIFY(!saveAs->isEnabled());
            QVERIFY(!close->isEnabled());
        } else {
            QVERIFY(!f.window.isVisible());
        }
        QVERIFY(!f.dialogs.calls.contains(QStringLiteral("confirmDiscard")));
    }

    /**
     * The title names the active file without its folder, following Open and then a Save As to
     * another name, shows the modified marker only after a change fails to be written, and
     * returns to the application's name on close.
     */
    void TestMainWindow::titleFollowsFile() {
        Fixture f;
        QAction *open = f.action(QStringLiteral("openAction"));
        QVERIFY(open);
        QAction *saveAs = f.action(QStringLiteral("saveAsAction"));
        QVERIFY(saveAs);
        const QString path = QStringLiteral("dir/p.csrt");
        const QString copy = QStringLiteral("dir/q.csrt");
        f.fake.files[path] = LoadedRepertoire{populatedRepertoire(Colour::Black), false};
        f.dialogs.openPaths.push_back(path);
        f.dialogs.saveAsPaths.push_back(copy);

        open->trigger();

        QCOMPARE(f.window.windowTitle(), QStringLiteral("p.csrt[*] — Chess Strategy Review Tool"));
        QVERIFY(!f.window.isWindowModified());

        saveAs->trigger();

        QCOMPARE(f.window.windowTitle(), QStringLiteral("q.csrt[*] — Chess Strategy Review Tool"));
        QVERIFY(!f.window.isWindowModified());

        f.fake.unwritable.insert(copy);
        static_cast<void>(f.owner.submit(changedRepertoire(Colour::Black)));

        QCOMPARE(f.window.windowTitle(), QStringLiteral("q.csrt[*] — Chess Strategy Review Tool"));
        QVERIFY(f.window.isWindowModified());

        f.owner.close();

        QCOMPARE(f.window.windowTitle(), QStringLiteral("Chess Strategy Review Tool"));
        QVERIFY(!f.window.isWindowModified());
    }

    /** Rows: the five guarded routes. */
    void TestMainWindow::declineKeepsEverything_data() {
        addGuardedRoutes();
    }

    /**
     * With unsaved changes, declining the discard question, asked once after any chooser and,
     * for Open, after the file has loaded, leaves the working copy, the board's e2e4 move, its
     * e7–e5 arrow and its orientation as they were, writes no new file and keeps the window
     * open; nothing is left pending, so a later confirmPending() changes nothing. New makes a
     * Black repertoire on a board facing White, and Open loads a White one on a board facing
     * Black.
     */
    void TestMainWindow::declineKeepsEverything() {
        QFETCH(QString, actionName);
        QFETCH(QString, chooser);
        const QString tag = QString::fromLatin1(QTest::currentDataTag());
        Fixture f;
        QAction *command = actionName.isEmpty() ? nullptr : f.action(actionName);
        QVERIFY(actionName.isEmpty() || command);
        BoardGraphicsView *boardView = f.boardView();
        QVERIFY(boardView);
        prepareGuardedRoute(f, tag);
        if (tag == QStringLiteral("open")) {
            boardView->flip();
        }
        const bool flippedBefore = boardView->isFlipped();
        std::vector<QString> loadsWhenAsked;
        f.dialogs.onConfirm = [&f, &loadsWhenAsked] { loadsWhenAsked = f.fake.loads; };
        f.dialogs.confirmAnswers.push_back(false);
        const OwnerSnapshot before = snapshotOf(f.owner, f.fake);

        const bool closed = runGuardedRoute(f, command);

        QCOMPARE(f.dialogs.calls, choiceThenConfirm(chooser));
        const std::vector<QString> expectedLoads = tag == QStringLiteral("open") ?
                                                       std::vector{QStringLiteral("p.csrt")} :
                                                       std::vector<QString>{};
        QVERIFY(loadsWhenAsked == expectedLoads);
        QVERIFY(snapshotOf(f.owner, f.fake) == before);
        QCOMPARE(historyOf(f.session), QStringList{QStringLiteral("e2e4")});
        QVERIFY(holdsOnlyE7E5Arrow(f.session));
        QCOMPARE(f.fake.files.count(QStringLiteral("n.csrt")), std::size_t{0});
        QVERIFY(f.window.isVisible());
        QCOMPARE(closed, tag != QStringLiteral("window"));
        QCOMPARE(boardView->isFlipped(), flippedBefore);

        const std::vector<QString> loadsBefore = f.fake.loads;
        static_cast<void>(f.fileVm.confirmPending());

        QVERIFY(snapshotOf(f.owner, f.fake) == before);
        QVERIFY(f.fake.loads == loadsBefore);
        QCOMPARE(historyOf(f.session), QStringList{QStringLiteral("e2e4")});
    }

    /** Rows: the five guarded routes. */
    void TestMainWindow::confirmProceeds_data() {
        addGuardedRoutes();
    }

    /**
     * With unsaved changes, confirming the discard question, asked once after any chooser, lets
     * the route proceed: New opens an empty Black repertoire at `n.csrt`, Open opens `p.csrt`,
     * Close closes the working copy and keeps the window open with Save As and Close disabled,
     * and Exit and closing the window close it.
     */
    void TestMainWindow::confirmProceeds() {
        QFETCH(QString, actionName);
        QFETCH(QString, chooser);
        const QString tag = QString::fromLatin1(QTest::currentDataTag());
        Fixture f;
        QAction *command = actionName.isEmpty() ? nullptr : f.action(actionName);
        QVERIFY(actionName.isEmpty() || command);
        QVERIFY(f.action(QStringLiteral("saveAsAction")));
        QVERIFY(f.action(QStringLiteral("closeAction")));
        prepareGuardedRoute(f, tag);
        f.dialogs.confirmAnswers.push_back(true);

        runGuardedRoute(f, command);

        QCOMPARE(f.dialogs.calls, choiceThenConfirm(chooser));
        verifyRouteTookEffect(f, tag);
    }

    /**
     * When the working copy changes again while the discard question is open, the confirmed
     * Close asks once more, and closes the working copy after the second confirmation.
     */
    void TestMainWindow::renewedConfirmationAsksAgain() {
        Fixture f;
        QAction *close = f.action(QStringLiteral("closeAction"));
        QVERIFY(close);
        prepareGuardedRoute(f, QStringLiteral("close"));
        f.dialogs.confirmAnswers = {true, true};
        bool changed = false;
        f.dialogs.onConfirm = [&f, &changed] {
            if (changed) {
                return;
            }
            changed = true;
            f.fake.unwritable.insert(QStringLiteral("a.csrt"));
            static_cast<void>(f.owner.submit(changedAgainRepertoire(Colour::White)));
            f.fake.unwritable.erase(QStringLiteral("a.csrt"));
        };

        close->trigger();

        QCOMPARE(f.dialogs.calls.count(QStringLiteral("confirmDiscard")), 2);
        QVERIFY(!f.owner.isOpen());
    }

    /**
     * A New for Black confirmed over unsaved changes whose write fails shows the error after the
     * question, and leaves the working copy, apart from the failed save, the board's e2e4 move,
     * its e7–e5 arrow and its White-facing orientation as they were.
     */
    void TestMainWindow::confirmedFailureShowsError() {
        Fixture f;
        QAction *newBlack = f.action(QStringLiteral("newBlackAction"));
        QVERIFY(newBlack);
        BoardGraphicsView *boardView = f.boardView();
        QVERIFY(boardView);
        prepareGuardedRoute(f, QStringLiteral("new"));
        f.fake.unwritable.insert(QStringLiteral("n.csrt"));
        f.dialogs.confirmAnswers.push_back(true);
        OwnerSnapshot expected = snapshotOf(f.owner, f.fake);
        expected.saves += 1;

        newBlack->trigger();

        QCOMPARE(
            f.dialogs.calls,
            (QStringList{
                QStringLiteral("chooseNewPath"),
                QStringLiteral("confirmDiscard"),
                QStringLiteral("showError")}));
        QCOMPARE(f.dialogs.errors, QStringList{QStringLiteral("Could not save n.csrt: disk full")});
        QVERIFY(snapshotOf(f.owner, f.fake) == expected);
        QCOMPARE(historyOf(f.session), QStringList{QStringLiteral("e2e4")});
        QVERIFY(holdsOnlyE7E5Arrow(f.session));
        QVERIFY(!boardView->isFlipped());
    }

    /** Rows: the five guarded routes. */
    void TestMainWindow::cleanRoutesDoNotAsk_data() {
        addGuardedRoutes();
    }

    /**
     * With a clean working copy, no guarded route asks the discard question, and each takes
     * effect: New opens an empty Black repertoire at `n.csrt`, Open opens `p.csrt`, Close closes
     * the working copy, and Exit and closing the window close it.
     */
    void TestMainWindow::cleanRoutesDoNotAsk() {
        QFETCH(QString, actionName);
        const QString tag = QString::fromLatin1(QTest::currentDataTag());
        Fixture f;
        QAction *command = actionName.isEmpty() ? nullptr : f.action(actionName);
        QVERIFY(actionName.isEmpty() || command);
        QVERIFY(f.action(QStringLiteral("saveAsAction")));
        QVERIFY(f.action(QStringLiteral("closeAction")));
        prepareGuardedRoute(f, tag, WorkingCopy::Clean);

        runGuardedRoute(f, command);

        QVERIFY(!f.dialogs.calls.contains(QStringLiteral("confirmDiscard")));
        verifyRouteTookEffect(f, tag);
    }

    /**
     * With unsaved changes, an Open of a file that fails to load shows its error without asking
     * the discard question.
     */
    void TestMainWindow::refusedOpenDoesNotAsk() {
        Fixture f;
        QAction *open = f.action(QStringLiteral("openAction"));
        QVERIFY(open);
        openUnsaved(f.fake, f.owner, QStringLiteral("a.csrt"));
        f.fake.loadErrors[QStringLiteral("bad.csrt")] =
            RepertoireError{RepertoireError::Kind::Invalid, QStringLiteral("bad json")};
        f.dialogs.openPaths.push_back(QStringLiteral("bad.csrt"));

        open->trigger();

        QCOMPARE(
            f.dialogs.calls,
            (QStringList{QStringLiteral("chooseOpenPath"), QStringLiteral("showError")}));
    }

    /**
     * Checks that the guarded route tagged @p tag took effect in @p f: `new` left an empty Black
     * repertoire open at `n.csrt`, `open` left populatedRepertoire() for White open at `p.csrt`,
     * `close` closed the working copy and kept the window open with Save As and Close disabled,
     * and `exit` and `window` closed the window.
     */
    void TestMainWindow::verifyRouteTookEffect(const Fixture &f, const QString &tag) {
        if (tag == QStringLiteral("new")) {
            QCOMPARE(f.owner.activePath(), QStringLiteral("n.csrt"));
            QVERIFY(f.owner.repertoire() == (Repertoire{Colour::Black, {}}));
        } else if (tag == QStringLiteral("open")) {
            QCOMPARE(f.owner.activePath(), QStringLiteral("p.csrt"));
            QVERIFY(f.owner.repertoire() == populatedRepertoire(Colour::White));
        } else if (tag == QStringLiteral("close")) {
            QVERIFY(!f.owner.isOpen());
            QVERIFY(f.window.isVisible());
            QVERIFY(!f.action(QStringLiteral("saveAsAction"))->isEnabled());
            QVERIFY(!f.action(QStringLiteral("closeAction"))->isEnabled());
        } else {
            QVERIFY(!f.window.isVisible());
        }
    }

    /**
     * Rows: New and Open for each colour, with the action, its chooser and the repertoire's
     * colour.
     */
    void TestMainWindow::openedColourTurnsBoard_data() {
        QTest::addColumn<QString>("actionName");
        QTest::addColumn<QString>("chooser");
        QTest::addColumn<Colour>("colour");
        QTest::newRow("new White")
            << QStringLiteral("newWhiteAction") << QStringLiteral("chooseNewPath") << Colour::White;
        QTest::newRow("new Black")
            << QStringLiteral("newBlackAction") << QStringLiteral("chooseNewPath") << Colour::Black;
        QTest::newRow("open White")
            << QStringLiteral("openAction") << QStringLiteral("chooseOpenPath") << Colour::White;
        QTest::newRow("open Black")
            << QStringLiteral("openAction") << QStringLiteral("chooseOpenPath") << Colour::Black;
    }

    /**
     * New and Open turn the board to the repertoire's colour from the other side: the view
     * reports itself flipped exactly for Black, a click on the top-left square reports a8 for
     * White and h1 for Black, and the board looks like a reference view shown from that side.
     */
    void TestMainWindow::openedColourTurnsBoard() {
        QFETCH(QString, actionName);
        QFETCH(QString, chooser);
        QFETCH(Colour, colour);
        const bool black = colour == Colour::Black;
        Fixture f;
        QAction *command = f.action(actionName);
        QVERIFY(command);
        BoardGraphicsView *boardView = f.boardView();
        QVERIFY(boardView);
        if (chooser == QStringLiteral("chooseOpenPath")) {
            f.fake.files[QStringLiteral("r.csrt")] =
                LoadedRepertoire{populatedRepertoire(colour), false};
        }
        queuePath(f.dialogs, chooser, QStringLiteral("r.csrt"));
        if (!black) {
            boardView->flip();
        }
        ReferenceBoard reference(boardView->size(), black);
        const ClickRecorder clicks(boardView);

        command->trigger();

        QCOMPARE(boardView->isFlipped(), black);
        QCOMPARE(
            boardView->grab().toImage().convertToFormat(QImage::Format_RGB32),
            reference.view.grab().toImage().convertToFormat(QImage::Format_RGB32));
        QTest::mouseClick(
            boardView->viewport(),
            Qt::LeftButton,
            {},
            boardView->mapFromScene(QPointF(50, 50)));
        QCOMPARE(clicks.squares.size(), std::size_t{1});
        QVERIFY(clicks.squares.front() == (black ? csrt::test::H1 : csrt::test::A8));
    }

    /**
     * Rows: New and Open for each colour, with the action, its chooser and the repertoire's
     * colour.
     */
    void TestMainWindow::matchingSideStaysPut_data() {
        openedColourTurnsBoard_data();
    }

    /**
     * New and Open open the repertoire at `r.csrt` and leave a board already shown from its side
     * as it is: unflipped for White, flipped for Black, with a click on the top-left square
     * reporting a8 or h1.
     */
    void TestMainWindow::matchingSideStaysPut() {
        QFETCH(QString, actionName);
        QFETCH(QString, chooser);
        QFETCH(Colour, colour);
        const bool black = colour == Colour::Black;
        Fixture f;
        QAction *command = f.action(actionName);
        QVERIFY(command);
        BoardGraphicsView *boardView = f.boardView();
        QVERIFY(boardView);
        if (chooser == QStringLiteral("chooseOpenPath")) {
            f.fake.files[QStringLiteral("r.csrt")] =
                LoadedRepertoire{populatedRepertoire(colour), false};
        }
        queuePath(f.dialogs, chooser, QStringLiteral("r.csrt"));
        if (black) {
            boardView->flip();
        }
        const ClickRecorder clicks(boardView);

        command->trigger();

        QCOMPARE(f.owner.activePath(), QStringLiteral("r.csrt"));
        QVERIFY(
            f.owner.repertoire() == (chooser == QStringLiteral("chooseOpenPath") ?
                                         populatedRepertoire(colour) :
                                         Repertoire{colour, {}}));
        QCOMPARE(boardView->isFlipped(), black);
        QTest::mouseClick(
            boardView->viewport(),
            Qt::LeftButton,
            {},
            boardView->mapFromScene(QPointF(50, 50)));
        QCOMPARE(clicks.squares.size(), std::size_t{1});
        QVERIFY(clicks.squares.front() == (black ? csrt::test::H1 : csrt::test::A8));
    }

    /** Rows: the file commands other than a completed New or Open, each with its action. */
    void TestMainWindow::otherCommandsKeepOrientation_data() {
        QTest::addColumn<QString>("actionName");
        QTest::newRow("saveAs") << QStringLiteral("saveAsAction");
        QTest::newRow("failedSaveAs") << QStringLiteral("saveAsAction");
        QTest::newRow("close") << QStringLiteral("closeAction");
        QTest::newRow("cancelNew") << QStringLiteral("newWhiteAction");
        QTest::newRow("cancelOpen") << QStringLiteral("openAction");
    }

    /**
     * A Save As, successful or failed, a Close and a cancelled New or Open each take effect and
     * leave the flipped board, its e2e4 move and its arrow as they were.
     */
    void TestMainWindow::otherCommandsKeepOrientation() {
        QFETCH(QString, actionName);
        const QString tag = QString::fromLatin1(QTest::currentDataTag());
        Fixture f;
        QAction *command = f.action(actionName);
        QVERIFY(command);
        BoardGraphicsView *boardView = f.boardView();
        QVERIFY(boardView);
        openClean(f.fake, f.owner, QStringLiteral("a.csrt"));
        f.moveBoard();
        boardView->flip();
        if (tag == QStringLiteral("saveAs") || tag == QStringLiteral("failedSaveAs")) {
            f.dialogs.saveAsPaths.push_back(QStringLiteral("b.csrt"));
        }
        if (tag == QStringLiteral("failedSaveAs")) {
            f.fake.unwritable.insert(QStringLiteral("b.csrt"));
        }

        command->trigger();

        if (tag == QStringLiteral("saveAs")) {
            QCOMPARE(f.owner.activePath(), QStringLiteral("b.csrt"));
        } else if (tag == QStringLiteral("failedSaveAs")) {
            QCOMPARE(f.dialogs.errors.size(), 1);
        } else if (tag == QStringLiteral("close")) {
            QVERIFY(!f.owner.isOpen());
        } else {
            QCOMPARE(f.dialogs.calls.size(), 1);
        }
        QVERIFY(boardView->isFlipped());
        QCOMPARE(historyOf(f.session), QStringList{QStringLiteral("e2e4")});
        QVERIFY(holdsOnlyE7E5Arrow(f.session));
    }
} // namespace csrt::test

QTEST_MAIN(csrt::test::TestMainWindow)
#include "test_main_window.moc"
