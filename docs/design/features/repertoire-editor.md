---
type: feature-design
status: partly built
code-refs:
  csrt::application::ExplorePosition::currentResult: 876a9c7cbfed
  csrt::application::ExplorerSession::result: 256e6fb3037d
  csrt::application::ManageRepertoireFile: f6672f762ee5
  csrt::application::ManageRepertoireFile::ManageRepertoireFile: 76fd0b951349
  csrt::application::ManageRepertoireFile::close: 7e164df6a408
  csrt::application::ManageRepertoireFile::discardGuard: 435052f0e195
  csrt::application::ManageRepertoireFile::newRepertoire: e9add55c3008
  csrt::application::ManageRepertoireFile::open: c8ceafce7ab1
  csrt::application::ManageRepertoireFile::quit: e0025411ed6b
  csrt::application::ManageRepertoireFile::repertoireOpened: 5a52295fffff
  csrt::application::ManageRepertoireFile::saveAs: 4b44b738f6d4
  csrt::application::ManageRepertoireFile::stateChanged: c885a98840fd
  csrt::application::NeedsConfirmation: d7c47f0afedb
  csrt::application::OpeningExplorer: a92b115c459a
  csrt::application::RepertoireRepository: c33d52254ad8
  csrt::application::Session: 7c6f59c714bb
  csrt::application::SessionRepertoire: ffa6ed55e75d
  csrt::application::SessionRepertoire::create: 9d085bd35760
  csrt::application::SessionRepertoire::saveAs: 3f1f6870de63
  csrt::application::SessionRepertoire::submit: df3663350b1b
  csrt::data::FileRepertoireRepository::load: f4c6902e3ff9
  csrt::data::FileRepertoireRepository::save: 8a97529ab03d
  csrt::data::LichessExplorerService::LichessExplorerService: 151a272d4cf9
  csrt::data::LichessExplorerService::explore: 7dc918e8a27e
  csrt::data::LichessExplorerService::setAPIKey: f0cfdf7f9d20
  csrt::domain::PositionGraph::addMove: 08446158f5c4
  csrt::domain::PositionGraph::reachableWithout: 6b14455caa01
  csrt::domain::PositionGraph::removeMove: 666426ac26d1
  csrt::domain::PositionGraph::setExplorerData: af030904796a
  csrt::domain::PositionKey::PositionKey: 98b8f882417f
  csrt::domain::Repertoire: 95e19bf7c5d7
  csrt::presentation::RepertoireFileViewModel: 2223176f0c79
  csrt::presentation::RepertoireFileViewModel::RepertoireFileViewModel: 76c0797d25a1
  csrt::presentation::RepertoireFileViewModel::canClose: 4666a1ea9be3
  csrt::presentation::RepertoireFileViewModel::canSaveAs: 6a15eefea66e
  csrt::presentation::RepertoireFileViewModel::cancelPending: 8629b8c83991
  csrt::presentation::RepertoireFileViewModel::confirmPending: e1e1f9bd5c40
  csrt::presentation::RepertoireFileViewModel::isModified: 410a73614bca
  csrt::presentation::RepertoireFileViewModel::outcomeOf: 6de36dfa956a
  csrt::presentation::RepertoireFileViewModel::run: 817521d44509
  csrt::presentation::RepertoireFileViewModel::windowTitle: a2d1efee1781
  csrt::root::CompositionRoot::CompositionRoot: 69f6ff39b953
  csrt::test::TestManageRepertoireFile::openNewerFormatRefused: 734eefb94445
  csrt::test::TestPositionGraph::addingExistingMoveLeavesGraphUnchanged: 453faa94e115
  csrt::test::TestPositionGraph::keepsReachableTransposition: 747327a5738b
  csrt::test::TestPositionGraph::removesDisconnectedCycle: 9a341ba2f550
  csrt::test::TestPositionGraph::storesExplorerDataByKey: ee1f8319140a
  csrt::test::TestPositionGraph::transpositionsShareNode: aa75171d5b82
  csrt::test::openUnsaved: 75b68c577f10
  csrt::ui::FileDialogs: a91bea5d34d5
  csrt::ui::MainWindow: 58430a0d0556
  csrt::ui::MainWindow::MainWindow: 757f4e90c235
  csrt::ui::MainWindow::closeEvent: 19c04720aa36
  csrt::ui::MainWindow::initMenu: 9679f2ed7bcc
  csrt::ui::MainWindow::newRepertoire: 2e832b5e44b8
  csrt::ui::MainWindow::openRepertoire: e825890a84b3
  csrt::ui::MainWindow::saveRepertoireAs: 17c8defa7397
  csrt::ui::MainWindow::settle: 995f512b344d
  csrt::ui::MainWindow::showFileState: 2302f40ca61e
  csrt::ui::QtFileDialogs: d7d413f08d06
  csrt::ui::QtFileDialogs::showError: 0b6e69bc5381
---

# Repertoire editor

Players preparing openings for White or Black can create, open, copy and close local
{term}`repertoire` files. Recording {term}`lines <line>` and reviewing {term}`saved statistics`
are planned. This design follows the work from the board to a local file, covering
[REP-FILE-001–008](../../requirements/repertoire-editor.md#keep-separate-repertoires),
[REP-LINE-001–005](../../requirements/repertoire-editor.md#explore-and-record-decisions),
[REP-REMOVE-001–002](../../requirements/repertoire-editor.md#remove-a-move),
[REP-STATS-001–004](../../requirements/repertoire-editor.md#preserve-the-evidence-behind-decisions)
and [REP-SAVE-001–004](../../requirements/repertoire-editor.md#protect-the-players-work).

## Goals and non-goals

Keep ordinary board exploration separate from decisions the player deliberately records. Let
the player follow and edit a {term}`repertoire` one position at a time, keep independent files,
and recover unsaved work after a write fails. The
[requirements' scope limits](../../requirements/repertoire-editor.md#scope-limits) exclude a
full move tree, drills, coverage and engine analysis, and conversion to other formats. The
operating system handles management of closed files.

## Using it

:::{depends} LichessExplorerService::LichessExplorerService LichessExplorerService::setAPIKey
The current app requires a Lichess token at startup. The default Lichess adapter calls
`qFatal` when the token is missing.
:::

### Open a repertoire

:::{depends} MainWindow::initMenu MainWindow::showFileState RepertoireFileViewModel::windowTitle RepertoireFileViewModel::isModified RepertoireFileViewModel::canSaveAs RepertoireFileViewModel::canClose QtFileDialogs
Under **File → New**, choose **White** or **Black**, then choose a filename to create an
empty repertoire. The save dialog defaults to the `.csrt` extension.
**Open** restores a repertoire from disk. Both start at the initial position with the
repertoire's colour at the bottom. The title shows the filename, including its extension,
beside **Chess Strategy Review Tool**.

While a repertoire is open, **Save As** writes a copy and makes the chosen file active.
**Close** releases the repertoire and leaves the player free to continue exploring the
current position. With no file open the title shows just the application name, and
**Save As** and **Close** are disabled.
:::

### Record a choice

:::{planned} Record and autosave lines
:::

The player tries moves on the [chessboard](chessboard.md), undoes any experiments and chooses
**Add line** when the line they want is on the board. At the current position, they can follow
{term}`recorded continuations <recorded continuation>` alongside the opening explorer.

## Components and state

The editor builds on the [Session's state and invariants](../components/session.md#state-and-invariants),
the [board's move history](../components/board-and-notation.md#state-and-invariants) and the
[ExplorerSession's stored results](../components/explorer-session.md#state-and-invariants).

:::{depends} Repertoire RepertoireRepository FileRepertoireRepository::load FileRepertoireRepository::save
The domain's {cref}`Repertoire` pairs a colour with an independent position graph. The
{cref}`RepertoireRepository` port takes a file path and exchanges whole repertoire values with
the application. The file adapter loads a detached value and saves a complete value.
:::

### Working copy and file commands

:::{depends} CompositionRoot::CompositionRoot MainWindow::MainWindow ManageRepertoireFile::ManageRepertoireFile RepertoireFileViewModel::RepertoireFileViewModel ManageRepertoireFile::newRepertoire ManageRepertoireFile::open ManageRepertoireFile::saveAs ManageRepertoireFile::close ManageRepertoireFile::quit
:::

| Owner | State or responsibility |
| --- | --- |
| {cref}`Session` | Owns the board and arrows and [starts fresh navigation](../components/session.md#operations-and-notifications). |
| {cref}`SessionRepertoire` | Owns the [working copy, active path, unsaved flag and revision](../components/session-repertoire.md) and performs all writes. |
| {cref}`ManageRepertoireFile` | Handles **New**, **Open**, **Save As**, **Close** and the quit guard. Relays state changes and announces the colour after opening. |
| {cref}`RepertoireFileViewModel` | Supplies the title, modified flag and command availability. Holds a command awaiting confirmation and prepares error messages. |
| {cref}`MainWindow` | Runs the File menu and uses {cref}`FileDialogs` for paths, discard decisions and errors. |

```{diagram}
:alt: MainWindow passes file commands through RepertoireFileViewModel to ManageRepertoireFile, which resets navigation and loads repertoires. SessionRepertoire saves through the same repository port.
:unnumbered:

group "File commands" across @layout {
    group "Commands" down @layout {
        window = component "MainWindow" @ui_box
        vm = component "RepertoireFileViewModel" @presentation_box
        files = component "ManageRepertoireFile" "Coordinates navigation and the working copy." @app_box
        copy = component "SessionRepertoire" @app_box
        disk = component "Repertoire file" @external
    }
    group "Collaborators" down @layout {
        dialogs = component "FileDialogs" @ui_box
        board = component "Session" "Owns the board position and arrows." @app_box
        repository = component "RepertoireRepository" "Loads and saves whole repertoires." "App-owned port" @app_box
        adapter = component "File adapter" @data_box
    }
}

window -> dialogs "Asks for paths and decisions"
window -> vm "File commands"
vm -> files "Calls use case"
files -> board "Starts fresh navigation"
files -> copy "Create, install, save as or close"
files -> repository "Loads"
copy -> repository "Saves"
adapter -> repository "Implements"
adapter -> disk "Reads and writes"
```

Presentation uses the [file use case](../../api/app/manage-repertoire-file.md) to read state
and receive notifications ([ADR-0005](../../adr/0005-reach-the-app-layer-only-through-use-cases.md),
[ADR-0006](../../adr/0006-allow-qt-core-in-the-app-layer.md)). The composition root supplies
the collaborators ([ADR-0002](../../adr/0002-keep-the-composition-root-free-of-application-behaviour.md)).

### Editing commands

:::{planned} Record and autosave lines
:::

`EditRepertoire` reads the route from the board session and the working copy from
{cref}`SessionRepertoire`. **Add line** and **Remove** each read both owners in one
synchronous call. The use case supplies recorded continuations to the editor's view model. For
**Add line**, **Remove** and **Save current results**, it submits a complete candidate to
{cref}`SessionRepertoire`. The same view model reads save state and issues **Retry** through
{cref}`ManageRepertoireFile`. See
[why file and editing commands are separate](#separate-file-commands-from-editing).

## Flows

### How a file becomes active

:::{depends} MainWindow::newRepertoire MainWindow::openRepertoire MainWindow::saveRepertoireAs ManageRepertoireFile::newRepertoire ManageRepertoireFile::open ManageRepertoireFile::saveAs ManageRepertoireFile::close ManageRepertoireFile::quit ManageRepertoireFile::discardGuard MainWindow::settle MainWindow::closeEvent RepertoireFileViewModel::run RepertoireFileViewModel::confirmPending RepertoireFileViewModel::cancelPending
:::

1. **New**, **Open** and **Save As** ask for a path. Cancelling the dialog ends the command
   before any read, write or discard question. **Open** loads and validates a separate
   repertoire first. It refuses a newer minor version before asking about unsaved work.
2. **New**, **Open**, **Close** and quitting check for unsaved work. If the player needs to
   [confirm discard](#tie-confirmation-to-the-working-copy-revision), the
   [file view model](../../api/presentation/repertoire-file-vm.md) holds the command and
   revision. Declining drops the command. Confirming repeats it with that revision, so
   **Open** reads and checks the file again.
3. Once the guard allows replacement, **New** asks the
   [working copy owner](../components/session-repertoire.md#operations-and-notifications)
   to write an empty repertoire of the chosen colour and install it on success. **Open**
   installs the loaded value, including its moves and saved statistics. The owner announces
   the new copy with its path and a clear unsaved flag.
4. The file use case asks the [board session](../components/session.md#position-change-notifications)
   to start fresh navigation. The [board](chessboard.md#how-the-position-is-shared) clears
   selection and targets even if it was already at the start. The explorer follows the
   starting position and [reuses stored results](../components/explorer-session.md#answer-or-ask).
   Finally {cref}`ManageRepertoireFile::repertoireOpened` tells the view model which colour
   the [board should show at the bottom](chessboard.md#components-and-state).

**Save As** skips the discard guard. It writes the whole copy, including unsaved changes.
Choosing the active path replaces that file. Choosing another leaves the previous file intact.
**Close** releases the copy once the guard allows it. Both commands leave the board, history,
arrows, selection and orientation alone.

**Exit** closes the main window. Like closing the window directly, it runs the quit guard.
The guard only decides whether quitting is allowed. If the player declines to discard,
the window stays open.

### What travels in a .csrt file

A `.csrt` file travels between installations on its own. The
[Repertoire file format](../specifications/repertoire-format.md#the-document) defines its contents.

### Opening a newer minor read-only

:::{planned} Open newer minor files read-only
:::

The file use case uses the reader's [newer-minor flag](../specifications/repertoire-format.md#reading-a-file-of-another-version)
to set a read-only flag on the working copy in {cref}`SessionRepertoire`. The player can
navigate and consult saved statistics. The owner skips writes to the read-only source.
The file and editing commands follow the format's
[read-only and Save As rules](../specifications/repertoire-format.md#newer-minor-files).

### How Add line chooses the moves

:::{planned} Record and autosave lines
:::

`EditRepertoire` reads the [board history](../components/board-and-notation.md#state-and-invariants)
on demand and submits a complete candidate to {cref}`SessionRepertoire`. Playing and undoing moves changes
navigation alone. For example, after **3.Bc4**, undo and **3.Bb5**, the history contains the
bishop move to b5.

```{diagram}
:alt: EditRepertoire replays the board history on a copy. SessionRepertoire accepts changes, saves if writable and announces the save state. If the write fails, the editor shows Unsaved and offers Retry.
:numbered:

group "Add line" across @layout {
    group "Editor" down @layout {
        view = component "Editor view model" "Shows Unsaved and offers Retry if the write fails." @presentation_box
        files = component "ManageRepertoireFile" "Reports the save state." @app_box
    }
    group "Editing" down @layout {
        board = component "Session" @app_box
        edit = component "EditRepertoire" "Replays the route on a candidate graph." @app_box
        copy = component "SessionRepertoire" "Stops if unchanged. Otherwise accepts the candidate." @app_box
        repository = component "RepertoireRepository" "App-owned port" @app_box
    }
}

view -> edit "Add line"
edit -> board "Read board history"
edit -> copy "Read working copy"
edit -> copy "Submit complete candidate"
copy -> repository "Save to active path if writable"
repository -> copy "Success or failure" notification
copy -> files "Copy changed with save state" notification
view -> files "Read save state"
```

:::{depends} PositionGraph::addMove PositionKey::PositionKey
**Add line** walks the history from the root, including the opponent's moves.
{cref}`PositionGraph::addMove` returns the existing or newly reached {term}`position key`
at each step. Existing moves keep their order. The same key shares a node, even when a move
returns to the root. The walk ends with the finite board history. An empty history or an
unchanged candidate is a no-op.
:::

On a board change or edit, the editing use case looks up the current key in the graph, even if
the player reached it by an unrecorded route. The view shows recorded continuations
independently of the explorer rows and marks matches by {term}`UCI move`. A continuation with
no matching row remains playable with the ordinary board command. **Add line** fills any gaps
in the route used to reach it.

### Which continuations removal would lose

:::{planned} Remove recorded moves
:::

1. `EditRepertoire` previews the selected removal on a copy using
   [root reachability](#prune-by-reachability) and compares the edge sets.
   If other continuations would disappear, it returns the same
   [confirmation result](#tie-confirmation-to-the-working-copy-revision) as the discard guard,
   with the revision and a list of those continuations for the player. Removing only the
   selected move needs no confirmation. For example, removing
   **1.d4** can lose **1...Nf6** while leaving **3.Nc3** reachable through **1.c4**.
2. Cancellation drops the preview. On confirmation, presentation calls **Remove** again with
   the revision the player confirmed. If the working copy or its revision changed, the use
   case recomputes the consequences and asks again if necessary.
3. Accepted removal uses the same [autosave](#how-saves-fail-safely) as **Add line**.

### When statistics become evidence

:::{planned} Capture and review statistics
:::

:::{depends} ExplorerSession::result ExplorePosition::currentResult PositionGraph::setExplorerData
1. For a nonempty **Add line** route, the editing use case asks the explorer use case for
   stored results by key, from the starting position through the final position. The explorer
   use case reads copies through {cref}`ExplorerSession::result`, which does no fetching.
   Playing through the line gives the explorer a chance to fetch those results. Results from
   before the repertoire opened are also eligible. The editing use case fills missing
   snapshots on the candidate before handing it to {cref}`SessionRepertoire`. A position without
   a stored result can gain a snapshot on a later addition or explicit save. Existing
   snapshots stay intact.
2. On revisit, the explorer shows **Saved** when a {term}`snapshot` exists and labels
   {term}`live results` separately. The ordinary explorer is available when there is no snapshot.
   Replies can supply a later capture. The working copy changes only through an editing command.
3. **Refresh** requests current results for the displayed key through the
   [opening explorer](opening-explorer.md#how-statistics-reach-the-table).
   For **Save current results**, the editing use case reads {cref}`ExplorePosition::currentResult`
   from the explorer use case and rechecks that the displayed key has both a recorded node
   and a successful result. It replaces just that snapshot on the candidate and submits it
   to {cref}`SessionRepertoire` for [autosave](#how-saves-fail-safely). Only that explicit
   command replaces an existing snapshot. Both capture and explicit save store the snapshot
   on the candidate through {cref}`PositionGraph::setExplorerData`.
:::

## Failure behaviour

### Files that fail to open or replace the working copy

:::{depends} ManageRepertoireFile::open ManageRepertoireFile::newRepertoire ManageRepertoireFile::saveAs RepertoireFileViewModel::outcomeOf MainWindow::settle QtFileDialogs::showError
The window shows the path and cause as plain text. A read or validation failure ends
**Open** before the discard prompt. For a newer minor version the message explains that
a newer version of the app wrote the file. A failed **New** write preserves the previous
working copy even after discard was authorised. A failed **Save As** preserves the active
path and save state. In each case, the board and any unsaved edits stay available.
:::

### How saves fail safely

:::{planned} Record and autosave lines
:::

An illegal step aborts **Add line** before `EditRepertoire` submits the candidate.
{cref}`SessionRepertoire` ignores an unchanged candidate. It accepts a changed candidate even
when the file is read-only. For a writable file it writes the whole repertoire to the active
path once, synchronously. For a [read-only file](#opening-a-newer-minor-read-only) it skips
the write. In both cases it announces the change and the resulting save state together.

The [working copy owner](../components/session-repertoire.md#failure-behaviour) keeps a
changed candidate in memory if the write fails. The editor reports **Unsaved**, explains
the path and cause and offers **Retry** through {cref}`ManageRepertoireFile`. **Retry** writes
the latest complete copy, including earlier unsaved changes. See
[why the owner saves changes](#let-the-working-copy-owner-save-changes).

### Failed refresh

:::{planned} Capture and review statistics
:::

A refresh failure appears in the live display so the player can distinguish the previous
result from a fresh one. The [stored result](../components/explorer-session.md#failure-behaviour)
remains available and the saved snapshot stays intact.

### What works without Lichess

:::{planned} Work offline
:::

The app starts without Lichess credentials and the credentials file is optional at deployment.
The live explorer reports that it is unavailable when credentials or network access are missing.
Opening, navigating, editing and saving a repertoire and consulting its saved statistics remain
available locally.

## Design decisions

### Give the working copy its own owner

:::{depends} ManageRepertoireFile::newRepertoire ManageRepertoireFile::open ManageRepertoireFile::ManageRepertoireFile
The board and explorer use cases follow {cref}`Session`. Putting the working copy there would
send them notifications about repertoire changes they don't use. Separate owners also keep
test fakes small. A use case that needs only navigation or only the repertoire can be tested
with a fake for just that owner.

{cref}`SessionRepertoire` needs no reference to the board session. {cref}`ManageRepertoireFile`
coordinates the two owners.

On **New** and **Open**, observers of {cref}`ManageRepertoireFile::stateChanged` can see
the new file while the board still shows the previous position. Observers that need both
can wait for {cref}`ManageRepertoireFile::repertoireOpened`, emitted after the board reset.
:::

### Let the working copy owner save changes

:::{depends} SessionRepertoire::create SessionRepertoire::saveAs SessionRepertoire::submit
{cref}`SessionRepertoire` writes through {cref}`RepertoireRepository` for **New**, **Save As**
and changed candidates. Under
[ADR-0003](../../adr/0003-one-source-of-truth-for-every-piece-of-shared-state.md), only the
owner can change the unsaved flag. A separate writer would need a way to tell the owner
to clear it. Doing the write itself lets the owner announce the change and its save state
together.
:::

### Tie confirmation to the working copy revision

:::{depends} ManageRepertoireFile::discardGuard RepertoireFileViewModel::run RepertoireFileViewModel::confirmPending MainWindow::settle
The discard guard returns {cref}`application::NeedsConfirmation` with the revision the
player is being asked to discard. If the revision changes before the answer arrives,
the use case checks the current state. It asks again if that copy is unsaved and proceeds
without prompting if it is clean. An earlier answer cannot authorise losing later edits.

Returning [the question](../../api/app/confirmation.md) keeps the prompt in the UI and uses
the existing [use-case boundary](../../adr/0005-reach-the-app-layer-only-through-use-cases.md).
A confirmation port would require the app layer to call back for an answer.

The discard guard and the [planned **Remove** command](#which-continuations-removal-would-lose)
share one app-layer confirmation result type. Both decisions apply only to the revision
the player reviewed.
:::

### Separate file commands from editing

:::{depends} ManageRepertoireFile
{cref}`ManageRepertoireFile` needs to load files and restart navigation. Combining it with
[editing commands](#editing-commands) would also bring in the board history, graph changes
and explorer results needed to record lines. In the [planned editing workflow](#editing-commands),
the editor's view model reads save state and issues **Retry** through
{cref}`ManageRepertoireFile` so `EditRepertoire` need not duplicate either responsibility.
:::

### Protect the last saved file

:::{depends} FileRepertoireRepository::save
{cref}`FileRepertoireRepository::save` uses `QSaveFile` with the direct-write fallback disabled.
A temporary file beside the destination permits atomic replacement. If the folder refuses new
files, a direct write would overwrite the existing destination and could lose the last saved
copy on a partial failure. This protects
[REP-SAVE-002](../../requirements/repertoire-editor.md#protect-the-players-work).
:::

### Read history on demand and save accepted edits serially

:::{planned} Record and autosave lines
:::

The editor obtains the current route from the board when the player chooses **Add line**.
The board history already reflects undo, and the editor needs the route only when recording
it. Serial, synchronous saves keep completion order simple. A background writer would have to
track which revision had finished saving.

### Prune by reachability

:::{depends} PositionGraph::removeMove PositionGraph::reachableWithout
{cref}`PositionGraph::removeMove` starts at the root without crossing the selected edge, visits
each reachable node once and drops unreachable nodes with their snapshots. This preserves a
{term}`transposition` still reached by another route. The root and any snapshot it holds survive
even when all its continuations are removed. Counting incoming edges would leave disconnected
cycles behind.
:::

### Keep the explorer port unchanged for editor refresh

:::{planned} Capture and review statistics
:::

:::{depends} OpeningExplorer LichessExplorerService::explore
The editor uses the existing
[ExplorerSession refresh operation](../components/explorer-session.md#answer-or-ask).
The Lichess adapter fetches each request, so the port needs no request identity or cache
policy for this flow. The [reply handling](../components/explorer-session.md#when-a-reply-arrives)
defines which result is available to capture.
:::

## Open questions

- **Record and autosave lines.** How long does a synchronous save pause the interface for a
  populated repertoire, including its snapshots? The stage measures this before deciding
  whether the pause warrants background writes and revision tracking.
- **Open newer minor files read-only.** What happens if **Save As** targets the active
  newer-minor file? The existing Save As decision allows the active path, and the format
  decision requires preserving keys the app cannot read in the source file. This stage needs
  a decision for that case.

## Stages

The planned stage boundaries are proposed for review. A built stage listed against a
requirement supplies a tested part of it. The player-facing requirement is complete when its
flow is in place.

| Stage | State | Observable outcome | Requirements |
| --- | --- | --- | --- |
| Position graph | Built 2026-12-08 (`b57427d`) | Domain tests exercise ordered moves, shared positions, pruning and snapshots. | [REP-LINE-002–005](../../requirements/repertoire-editor.md#explore-and-record-decisions), [REP-REMOVE-001](../../requirements/repertoire-editor.md#remove-a-move), [REP-STATS-001–002, REP-STATS-004](../../requirements/repertoire-editor.md#preserve-the-evidence-behind-decisions) |
| Repertoire value and colour | Built 2026-12-09 (`72b0f0a`) | Domain tests verify colour, equality and independent copies. | [REP-FILE-001–003, REP-FILE-005](../../requirements/repertoire-editor.md#keep-separate-repertoires) |
| File repository | Built 2026-12-09 (`c1888e8`) | Codec and adapter tests round-trip files, check version handling and preserve an existing file on a failed write. | [REP-FILE-003, REP-FILE-005, REP-FILE-007–008](../../requirements/repertoire-editor.md#keep-separate-repertoires), [REP-SAVE-002](../../requirements/repertoire-editor.md#protect-the-players-work) |
| Explorer results owner | Built 2026-12-09 (`8c81428`) | [ExplorerSession tests](../components/explorer-session.md#tests) verify that results can be retrieved and refreshed by key. | [REP-STATS-001, REP-STATS-003–004](../../requirements/repertoire-editor.md#preserve-the-evidence-behind-decisions) |
| Open and manage files | Built 2026-12-21 (`fb1295d`) | Players can create, open, copy and close files. Tests exercise discard confirmation with unsaved changes. | [REP-FILE-001–007](../../requirements/repertoire-editor.md#keep-separate-repertoires), [REP-SAVE-004](../../requirements/repertoire-editor.md#protect-the-players-work) |
| Record and autosave lines | Planned | Record and follow continuations, reopen an autosaved line and recover from a failed write. | [REP-LINE-001–005](../../requirements/repertoire-editor.md#explore-and-record-decisions), [REP-SAVE-001–004](../../requirements/repertoire-editor.md#protect-the-players-work) |
| Remove recorded moves | Planned | Preview a removal, cancel it or confirm and reopen the pruned repertoire. | [REP-REMOVE-001–002](../../requirements/repertoire-editor.md#remove-a-move) |
| Capture and review statistics | Planned | Reopen saved statistics, refresh live results and explicitly replace a snapshot. | [REP-STATS-001–004](../../requirements/repertoire-editor.md#preserve-the-evidence-behind-decisions) |
| Work offline | Planned | Start and complete the edit and save workflow without a live explorer. | [REP-FILE-008](../../requirements/repertoire-editor.md#keep-separate-repertoires) |
| Open newer minor files read-only | Planned | Open a newer minor file, then use Save As to create an editable copy at a separate path. [Compatibility rules](../specifications/repertoire-format.md#newer-minor-files) | [REP-FILE-003, REP-FILE-005, REP-FILE-007](../../requirements/repertoire-editor.md#keep-separate-repertoires) |
| Migrate the first older major | Planned with the first major-version change | Open a file of the previous major and verify its next save uses the current version. [Migration rules](../specifications/repertoire-format.md#older-major-files) | [REP-FILE-003, REP-FILE-007](../../requirements/repertoire-editor.md#keep-separate-repertoires) |

:::{depends} ManageRepertoireFile::open TestManageRepertoireFile::openNewerFormatRefused
Until **Open newer minor files read-only**, **Open** refuses a newer minor version before
any discard prompt. The use-case test checks that the working copy is unchanged and the
repository receives no write. This enforces
[ADR-0008's write-back constraint](../../adr/0008-version-the-repertoire-format-with-major-and-minor-numbers.md#consequences).
:::

## Tests

:::{depends} TestPositionGraph::addingExistingMoveLeavesGraphUnchanged TestPositionGraph::transpositionsShareNode TestPositionGraph::keepsReachableTransposition TestPositionGraph::removesDisconnectedCycle TestPositionGraph::storesExplorerDataByKey
{ref}`TestPositionGraph <test-index-testpositiongraph>` checks duplicate additions, shared
nodes, preserving a reachable transposition after removal, pruning a disconnected cycle and
storing a snapshot by key.
:::

See also {ref}`TestRepertoire <test-index-testrepertoire>`,
{ref}`TestRepertoireJson <test-index-testrepertoirejson>` and
{ref}`TestFileRepertoireRepository <test-index-testfilerepertoirerepository>`.

The file commands have tests at each boundary.

| Layer | Suites |
| --- | --- |
| App | {ref}`TestSession <test-index-testsession>`, {ref}`TestSessionRepertoire <test-index-testsessionrepertoire>`, {ref}`TestManageRepertoireFile <test-index-testmanagerepertoirefile>` and {ref}`TestNavigationWithRepertoire <test-index-testnavigationwithrepertoire>` |
| Presentation | {ref}`TestRepertoireFileViewModel <test-index-testrepertoirefileviewmodel>` and {ref}`TestFileCommandsOnViews <test-index-testfilecommandsonviews>` |
| UI | {ref}`TestMainWindow <test-index-testmainwindow>` and {ref}`TestQtFileDialogs <test-index-testqtfiledialogs>` |

:::{depends} openUnsaved RepertoireFileViewModel::isModified MainWindow::showFileState
The File menu has no editing command yet. To exercise the modified title marker and discard
prompt, tests use {cref}`openUnsaved` to submit a changed candidate to a repository that
fails the write.
:::

The full editor checks follow the [acceptance criteria](../../requirements/repertoire-editor.md#acceptance-criteria).

| Criterion | Check |
| --- | --- |
| REP-AC-001 | Create two White files and a Black file. Check names, independent choices, starting position, empty history and orientation on open. Close mid-line and continue navigating. |
| REP-AC-002 | Save As, edit the copy, reopen it elsewhere and compare moves and counts. Reopen the original and verify its contents. With a newer minor file and a separate destination, check that Save As warns and preserves the source bytes. |
| REP-AC-003 | Run the bishop example with a fake explorer omitting a recorded move. Follow that move, add both alternatives and both Black replies, then repeat an addition and verify there is no extra write. |
| REP-AC-004 | Use both move orders from the requirements and compare continuations and snapshots through each. Cancel removal and check there is no write, then confirm and reopen. Also remove a leaf and a route into a cycle. |
| REP-AC-005 | Use results fetched before opening the file, and deliver missing, late and out-of-order replies. Check capture at the starting and final positions and verify Add line sends no explorer requests. Add an overlapping line that fills one missing snapshot and preserves another despite different live results. Refresh, explicitly replace one snapshot and reopen. Fail a refresh and verify the previous values and saved snapshots survive. Remove all lines and check that the root keeps its snapshot. |
| REP-AC-006 | Launch without credentials and separately with the network unavailable. Read saved figures, navigate, add and remove lines, then reopen offline. |
| REP-AC-007 | Fail writes and commits against a known file and compare its bytes. Cancel each discard prompt, retry several accumulated edits, then verify confirmed discard separately. Fail Save As and check the active path. |
| REP-AC-008 | With unsaved work open, try truncated JSON, an unsupported major version, an illegal edge and a missing record for a reachable position. Check for an error before any discard prompt and verify that the board, path and edits are intact. |

## Design changes

- **2026-12-09 · Explorer results owner (`b5e198d`, implemented in `8c81428`).** The design
  dropped the fresh-navigation-session limit. REP-FILE-004 already calls for a board reset, and
  discarding fetched results when opening a file served no requirement. The results moved to
  the app-layer [ExplorerSession](../components/explorer-session.md).

## Related

- [Repertoire editor requirements](../../requirements/repertoire-editor.md)
- [Repertoire file format](../specifications/repertoire-format.md)
- [Layering design](../../architecture/layering-design.md#where-state-lives)
- [ADR-0008 on format versions](../../adr/0008-version-the-repertoire-format-with-major-and-minor-numbers.md)
  and [ADR-0009 on migration](../../adr/0009-migrate-older-repertoire-files-outside-the-reader.md)
