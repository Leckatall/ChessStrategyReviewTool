---
type: feature-design
status: partly built
code-refs:
  csrt::application::ExplorePosition::currentResult: 876a9c7cbfed
  csrt::application::ExplorerSession::result: 256e6fb3037d
  csrt::application::ManageRepertoireFile: f6672f762ee5
  csrt::application::OpeningExplorer: a92b115c459a
  csrt::application::RepertoireRepository: c33d52254ad8
  csrt::application::Session: 7c6f59c714bb
  csrt::application::SessionRepertoire: ffa6ed55e75d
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
  csrt::test::TestPositionGraph::addingExistingMoveLeavesGraphUnchanged: 453faa94e115
  csrt::test::TestPositionGraph::keepsReachableTransposition: 747327a5738b
  csrt::test::TestPositionGraph::removesDisconnectedCycle: 9a341ba2f550
  csrt::test::TestPositionGraph::storesExplorerDataByKey: ee1f8319140a
  csrt::test::TestPositionGraph::transpositionsShareNode: aa75171d5b82
---

# Repertoire editor

Players preparing openings for White or Black can keep the {term}`lines <line>` they choose
and return to the {term}`saved statistics` behind those choices in later sessions. The design
follows that work from the board to a local file, covering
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

:::{planned} Open and manage files
:::

**New** starts a repertoire for either colour and **Open** restores one from disk. The filename
identifies the active repertoire. The board starts with the repertoire's colour at the bottom.
The player can copy the repertoire with **Save As** or return to ordinary exploration with
**Close**.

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

:::{planned} Open and manage files
:::

| Owner | State or responsibility |
| --- | --- |
| {cref}`Session` | Owns the board and arrows. One operation starts a fresh navigation and announces it. |
| {cref}`SessionRepertoire` | Owns the {term}`working copy` in the app layer. It holds an optional repertoire, the path, unsaved and read-only flags and a revision. It announces every change with the resulting save state, including installing a repertoire, adopting a path on **Save As**, closing the repertoire and accepting edits. Any required write to a writable file goes through the repository port before the announcement. |
| {cref}`ManageRepertoireFile` | Handles **New**, **Open**, **Save As**, **Close**, **Retry** and the quit guard. It reports success, a file error or a need for discard confirmation. View models read the filename and save state through it. |
| View models and widgets | View models expose command availability, the filename and save state. Widgets choose paths, display failures and collect confirmation decisions. |

```mermaid
flowchart TD
    UI[Widgets and view models] --> Files[ManageRepertoireFile]
    Files -->|Start fresh navigation| Board[Session]
    Files -->|Install, save or close| Copy[SessionRepertoire]
    Files -->|Load| Port[RepertoireRepository]
    Copy -->|Save| Port
    Adapter[File adapter] -. implements .-> Port
    Adapter --> Disk[Repertoire file]
```

Presentation uses the file use case to read state and receive notifications
([ADR-0005](../../adr/0005-reach-the-app-layer-only-through-use-cases.md),
[ADR-0006](../../adr/0006-allow-qt-core-in-the-app-layer.md)). The composition root supplies the
collaborators ([ADR-0002](../../adr/0002-keep-the-composition-root-free-of-application-behaviour.md)).

### Editing commands

:::{planned} Record and autosave lines
:::

`EditRepertoire` reads the route from the board session and the working copy from
{cref}`SessionRepertoire`. It supplies recorded continuations to the editor's view model. For
**Add line**, **Remove** and **Save current results**, it submits a complete candidate to
{cref}`SessionRepertoire`. The same view model reads save state and issues **Retry** through
{cref}`ManageRepertoireFile`. See
[why file and editing commands are separate](#separate-file-commands-from-editing).

## Flows

### How a file becomes active

:::{planned} Open and manage files
:::

1. For **New**, {cref}`ManageRepertoireFile` prepares an empty repertoire for the chosen colour.
   For **Open**, it asks the repository to load and validate a separate candidate before
   asking about discarding any unsaved work. Until the
   [newer-minor read-only stage](#stages) lands, it refuses a candidate whose minor version is
   newer than the reader supports, leaving the current working copy untouched.
2. Before replacement, **Close** or application exit, {cref}`ManageRepertoireFile` checks for
   unsaved work. If there is any, it returns
   [a request for confirmation](#tie-confirmation-to-the-working-copy-revision) with the
   working copy's revision. If the player agrees, presentation repeats the call with
   that revision. A changed revision makes the use case check again. Declining keeps the
   working copy open and, on quit, cancels the window close.
3. Once the guard allows **New** or **Open**, {cref}`ManageRepertoireFile` asks
   {cref}`SessionRepertoire` to install the candidate and path together with the unsaved flag clear.
   For **New**, the owner first writes the empty file and proceeds only on success. The file
   use case then asks the [board session](../components/session.md) to start a fresh navigation.
   The board session announces the starting position with empty history and no arrows.
   The views refresh even if the board was already at the start. The explorer keeps its
   [existing results](../components/explorer-session.md#state-and-invariants).
   See [why the two owners can change in turn](#give-the-working-copy-its-own-owner).
4. For **Save As**, {cref}`SessionRepertoire` writes the complete working copy, including unsaved
   edits, to the chosen path, which can be the active path. Only on success does the owner
   adopt the path and clear the unsaved flag. Navigation stays where it is.
5. For **Close**, {cref}`SessionRepertoire` releases the working copy and its snapshots. The board
   stays where it is and the player can keep exploring and undoing moves.

### What travels in a .csrt file

A `.csrt` file travels between installations on its own. The
[Repertoire file format](../specifications/repertoire-format.md#the-document) defines its contents.

### Opening a newer minor read-only

:::{planned} Open newer minor files read-only
:::

The file use case uses the reader's [newer-minor flag](../specifications/repertoire-format.md#reading-a-file-of-another-version)
to activate a read-only working copy. The player can navigate and consult saved statistics.
The file and editing commands follow the format's
[read-only and Save As rules](../specifications/repertoire-format.md#newer-minor-files).

### How Add line chooses the moves

:::{planned} Record and autosave lines
:::

`EditRepertoire` reads the [board history](../components/board-and-notation.md#state-and-invariants)
on demand and submits a complete candidate to {cref}`SessionRepertoire`. Playing and undoing moves changes
navigation alone. For example, after **3.Bc4**, undo and **3.Bb5**, the history contains the
bishop move to b5.

```mermaid
sequenceDiagram
    participant View as Editor view model
    participant Editor as EditRepertoire
    participant Session
    participant Copy as SessionRepertoire
    participant Files as Repository port
    participant Manage as ManageRepertoireFile
    View->>Editor: Add line
    Editor->>Session: Read board history
    Editor->>Copy: Read working copy
    Editor->>Editor: Replay route on a candidate graph
    Editor->>Copy: Submit complete candidate
    opt Candidate changed
        Copy->>Copy: Accept candidate
        opt File writable
            Copy->>Files: Save to active path
            Files-->>Copy: Success or failure
        end
        Copy-->>Manage: Working copy changed with save state
        View->>Manage: Read save state
        opt Write failed
            View->>View: Show Unsaved and offer Retry
        end
    end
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

:::{planned} Open and manage files
:::

A read or validation failure reports the path and cause before any discard prompt. A failed
**New** write preserves the old working copy even after discard was authorised. A failed
**Save As** preserves the previous path and save state. In each case, the board and any unsaved
edits stay available.

### How saves fail safely

:::{planned} Record and autosave lines
:::

An illegal step aborts **Add line** before `EditRepertoire` submits the candidate.
{cref}`SessionRepertoire` ignores an unchanged candidate. It accepts a changed candidate even when
the file is read-only. For a writable file, [the owner writes](#let-the-working-copy-owner-save-changes)
the whole repertoire to the active path once, synchronously. For a read-only file it skips
the write. In both cases it announces the change and the resulting save state together.

If the write fails, {cref}`SessionRepertoire` keeps the edit in memory as **Unsaved**. The last
successfully saved file stays intact. The editor reports the path and cause and offers
**Retry** through {cref}`ManageRepertoireFile`. On **Retry** or the next edit, {cref}`SessionRepertoire`
writes the latest complete working copy, including earlier unsaved changes. A successful
write clears the unsaved flag.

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

:::{planned} Open and manage files
:::

The board and explorer use cases follow {cref}`Session`. Putting the working copy there
would send them notifications about repertoire changes they don't use. Separate owners
also keep test fakes small. When a use case needs only navigation or only the repertoire,
its tests can supply a fake for just that owner.

{cref}`SessionRepertoire` needs no reference to the board session. The file use case coordinates
the two owners. A reader can briefly see the new repertoire with the old board, but the
second notification lets it read the final state. **Add line** and **Remove** each read both
owners in one synchronous call.

### Let the working copy owner save changes

:::{planned} Open and manage files
:::

{cref}`SessionRepertoire` writes through {cref}`RepertoireRepository` for the first save of a new
file, **Save As**, **Retry** and every accepted edit to a writable file. Under
[ADR-0003](../../adr/0003-one-source-of-truth-for-every-piece-of-shared-state.md), only the
owner can change the unsaved flag. A separate autosave class would need a way to tell the
owner to clear it. By doing the write itself, the owner can announce the edit and its save
state together without exposing a second operation to clear the flag.

### Tie confirmation to the working copy revision

:::{planned} Open and manage files
:::

The discard guard and **Remove** share one app-layer result type. A **Needs confirmation**
result includes the revision used to assess what the player would lose. Presentation can
ask the player and call again with that revision. If the revision has changed, the use case
re-evaluates the command so an earlier answer cannot authorise the loss of later edits.
Returning the question keeps the prompt in presentation and uses the existing
[use-case boundary](../../adr/0005-reach-the-app-layer-only-through-use-cases.md). A
confirmation port would require the app layer to call back into presentation for an answer.

### Separate file commands from editing

:::{planned} Open and manage files
:::

{cref}`ManageRepertoireFile` needs to load files and restart navigation. `EditRepertoire` needs the
board history, the repertoire graph and explorer results for capture. A single use case would
bring those editing dependencies into file management. **Open and manage files** therefore
builds only {cref}`ManageRepertoireFile`. The editor's view model can use it for save
state and **Retry** without duplicating either in `EditRepertoire`.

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
| Open and manage files | Planned | Create, open, copy and close files. Exercise discard against a dirty working copy in a use-case test. | [REP-FILE-001–007](../../requirements/repertoire-editor.md#keep-separate-repertoires), [REP-SAVE-004](../../requirements/repertoire-editor.md#protect-the-players-work) |
| Record and autosave lines | Planned | Record and follow continuations, reopen an autosaved line and recover from a failed write. | [REP-LINE-001–005](../../requirements/repertoire-editor.md#explore-and-record-decisions), [REP-SAVE-001–004](../../requirements/repertoire-editor.md#protect-the-players-work) |
| Remove recorded moves | Planned | Preview a removal, cancel it or confirm and reopen the pruned repertoire. | [REP-REMOVE-001–002](../../requirements/repertoire-editor.md#remove-a-move) |
| Capture and review statistics | Planned | Reopen saved statistics, refresh live results and explicitly replace a snapshot. | [REP-STATS-001–004](../../requirements/repertoire-editor.md#preserve-the-evidence-behind-decisions) |
| Work offline | Planned | Start and complete the edit and save workflow without a live explorer. | [REP-FILE-008](../../requirements/repertoire-editor.md#keep-separate-repertoires) |
| Open newer minor files read-only | Planned | Open a newer minor file, then use Save As to create an editable copy at a separate path. [Compatibility rules](../specifications/repertoire-format.md#newer-minor-files) | [REP-FILE-003, REP-FILE-005, REP-FILE-007](../../requirements/repertoire-editor.md#keep-separate-repertoires) |
| Migrate the first older major | Planned with the first major-version change | Open a file of the previous major and verify its next save uses the current version. [Migration rules](../specifications/repertoire-format.md#older-major-files) | [REP-FILE-003, REP-FILE-007](../../requirements/repertoire-editor.md#keep-separate-repertoires) |

From **Open and manage files** until **Open newer minor files read-only**, **Open** refuses a
candidate flagged as newer minor before any discard prompt. A use-case test checks that the
current working copy and the candidate's bytes are preserved. This enforces
[ADR-0008's write-back constraint](../../adr/0008-version-the-repertoire-format-with-major-and-minor-numbers.md#consequences)
before the editor can activate a read-only working copy.

## Tests

:::{depends} TestPositionGraph::addingExistingMoveLeavesGraphUnchanged TestPositionGraph::transpositionsShareNode TestPositionGraph::keepsReachableTransposition TestPositionGraph::removesDisconnectedCycle TestPositionGraph::storesExplorerDataByKey
{ref}`TestPositionGraph <test-index-testpositiongraph>` checks duplicate additions, shared
nodes, preserving a reachable transposition after removal, pruning a disconnected cycle and
storing a snapshot by key.
:::

See also {ref}`TestRepertoire <test-index-testrepertoire>`,
{ref}`TestRepertoireJson <test-index-testrepertoirejson>` and
{ref}`TestFileRepertoireRepository <test-index-testfilerepertoirerepository>`. The planned
editor checks follow the [acceptance criteria](../../requirements/repertoire-editor.md#acceptance-criteria).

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
