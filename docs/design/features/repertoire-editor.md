---
code-refs:
  csrt::application::ExplorerSession: 7540e5819024
  csrt::application::RepertoireRepository: c33d52254ad8
  csrt::application::Session: 2973217b46b2
  csrt::application::Session::playMove: 6e130ec55ee5
  csrt::application::Session::undoMove: 17ee3b9c0b9d
  csrt::data::FileRepertoireRepository: 6b3837f0d910
  csrt::data::FileRepertoireRepository::save: 8a97529ab03d
  csrt::data::LichessExplorerService::LichessExplorerService: 151a272d4cf9
  csrt::data::LichessExplorerService::explore: 7dc918e8a27e
  csrt::data::LichessExplorerService::setAPIKey: f0cfdf7f9d20
  csrt::domain::Board::history: 3168e9e5385d
  csrt::domain::Colour: 4d449f12b6b6
  csrt::domain::MoveData: f017445a4824
  csrt::domain::PositionGraph: b089d69b1185
  csrt::domain::PositionGraph::Edge: 9a3acef6089c
  csrt::domain::PositionGraph::Node: 4dc601e8b49a
  csrt::domain::PositionGraph::addMove: 08446158f5c4
  csrt::domain::PositionGraph::reachableWithout: 6b14455caa01
  csrt::domain::PositionGraph::removeMove: 666426ac26d1
  csrt::domain::PositionGraph::setExplorerData: af030904796a
  csrt::domain::PositionKey::PositionKey: 98b8f882417f
  csrt::domain::PositionMoves: f3ecbab08ee1
  csrt::domain::PositionStats: a8e107ad81b7
  csrt::domain::Repertoire: 95e19bf7c5d7
  csrt::test::TestPositionGraph::addingExistingMoveLeavesGraphUnchanged: 453faa94e115
  csrt::test::TestPositionGraph::keepsReachableTransposition: 747327a5738b
  csrt::test::TestPositionGraph::removesDisconnectedCycle: 9a341ba2f550
  csrt::test::TestPositionGraph::storesExplorerDataByKey: ee1f8319140a
  csrt::test::TestPositionGraph::transpositionsShareNode: aa75171d5b82
  src/app/session/explorer_session.cpp#answer-or-ask: 0b61c4343549
  src/app/session/explorer_session.cpp#store-explorer-replies: 366774733d0d
  src/app/usecases/explore_position.cpp#match-explorer-replies: 04d5960b0508
---

# Repertoire editor

::::{note}
**Status: partly built**

:::{depends} Repertoire PositionGraph PositionGraph::addMove PositionGraph::removeMove PositionGraph::setExplorerData RepertoireRepository FileRepertoireRepository ExplorerSession
The domain repertoire already holds its colour and its graph, which records moves, shares
positions, prunes unreachable lines and holds statistics. {cref}`RepertoireRepository` and
{cref}`FileRepertoireRepository` read and write repertoire files, but nothing in the app calls
them yet. {cref}`ExplorerSession` already keeps the explorer results in the app layer. The
editor commands, the session's working copy and integration with the explorer are proposed.
:::
::::

A player can try several continuations and choose **Add line** once to keep the one still on
the board. When they reopen the file, they can follow their choices and consult the evidence
they saved, even offline. The [editor requirements](../../requirements/repertoire-editor.md)
cover one position at a time. The editor needs no separate tree of all the ways to reach it.

## Who owns the open file

:::{depends} Session Repertoire Colour
Today {cref}`Session` owns the board and its arrows. The design extends that owner with one
optional working repertoire, its local path and whether it has unsaved changes. A repertoire
is a {cref}`Repertoire`: a domain value holding the player's {cref}`Colour` and a
{cref}`PositionGraph`. The path supplies
the display name. Two files for White have separate graphs even if their contents match.
:::

The [layering design](../../architecture/layering-design.md#where-state-lives) separates the
working copy from the lasting copy. Following [ADR-0003](../../adr/0003-one-source-of-truth-for-every-piece-of-shared-state.md),
only the session accepts a change to the working copy. It publishes the new state before
notifying readers. A view model can keep rows for display but cannot edit a node by reference.

| Participant | What crosses the boundary |
| --- | --- |
| File use case | Takes a path and, for creation, a colour. Reports success, a file error or a need for discard confirmation. Also handles retry, close and the application exit guard. |
| Editing use case | Reads the current path of moves, offers recorded continuations and saved evidence, and accepts add, remove and explicit snapshot commands. Sends each real change through the same autosave operation. |
| Explorer results owner in app ({cref}`ExplorerSession`) | Keeps the latest successful explorer result for each position fetched while the application runs, including positions the player has left, and announces each new result. Every successful reply updates it. |
| Explorer use case | Holds no state of its own. Passes the current position's result, new results and failures to presentation, asks for a refresh, and supplies the owner's results for initial capture and the current result eligible for explicit saving. |
| Repository port in app ({cref}`RepertoireRepository`) | Loads a detached repertoire from a path or writes a complete value to a path. The data adapter handles JSON and filesystem failures. |
| Presentation and widgets | View models expose command availability, rows, file name and save state. Widgets choose paths, display errors and return confirmation decisions. |

Presentation reads state and receives changes through use cases only
([ADR-0005](../../adr/0005-reach-the-app-layer-only-through-use-cases.md)). Qt Core signals
can carry these notifications ([ADR-0006](../../adr/0006-allow-qt-core-in-the-app-layer.md)).
The composition root supplies the adapter and collaborators
([ADR-0002](../../adr/0002-keep-the-composition-root-free-of-application-behaviour.md)).
The editor needs no catalogue of files.

[REP-FILE-001](../../requirements/repertoire-editor.md#keep-separate-repertoires),
[REP-FILE-002](../../requirements/repertoire-editor.md#keep-separate-repertoires)

## How a file becomes active

**New** builds a graph with just the starting position. **Open** reads and validates the
whole candidate separately. A read or validation error ends the operation before any
discard prompt. The current board, file and unsaved edits stay available.

If the active file has unsaved changes, ask before replacing it. Cancellation abandons the
candidate. For **New**, write the empty file after confirmation and before switching.
Keep the old working copy until the write succeeds, even if discard was authorised.
On success, install the repertoire and path together, clear the unsaved flag, return the board
to the starting position with empty history and no arrows, and put the repertoire colour at the
bottom. Explorer results already fetched stay available. Refresh the views even when both files
open at the same position.

**Save As** writes the complete working copy, including unsaved edits, to the chosen file,
which may be the active file itself. Only a successful write switches the active path and
clears the unsaved flag. Navigation continues where it was. Subsequent autosaves go to the copy.
A failure leaves the old path and save state in place.

A file written by a newer minor version of the format opens read-only: no edit or autosave
writes to it. Save As remains available and warns first that the copy leaves out data this
version can't read. The [file format](../specifications/repertoire-format.md#reading-a-file-of-another-version)
gives the rules.

**Close** releases the repertoire and its saved evidence. The board stays where it is and
the player can keep exploring and undoing moves. Closing the file and quitting the application
use the same discard guard as replacement. Cancelling a quit also cancels the window close.

[REP-FILE-003](../../requirements/repertoire-editor.md#keep-separate-repertoires),
[REP-FILE-004](../../requirements/repertoire-editor.md#keep-separate-repertoires),
[REP-FILE-005](../../requirements/repertoire-editor.md#keep-separate-repertoires),
[REP-FILE-006](../../requirements/repertoire-editor.md#keep-separate-repertoires),
[REP-FILE-007](../../requirements/repertoire-editor.md#keep-separate-repertoires)
[REP-SAVE-004](../../requirements/repertoire-editor.md#protect-the-players-work)

## How Add line chooses the moves

:::{depends} Board::history Session::playMove Session::undoMove
The [chessboard](chessboard.md) already supplies the route. {cref}`Board::history` returns
the moves still played, oldest first. After **3.Bc4**, undo and **3.Bb5**, only the bishop
move to b5 remains in that history. The editor reads it on demand. Playing and undoing
continue to change navigation alone.
:::

```mermaid
sequenceDiagram
    actor Player
    participant Editor as Editing use case
    participant Session
    participant Explorer as Explorer use case
    participant Files as Repository
    Player->>Editor: Add line
    Editor->>Session: Read board history and working repertoire
    Editor->>Explorer: Read available results for the route
    Editor->>Editor: Prepare the complete change using domain rules
    opt Graph changed
        Editor->>Session: Accept the edited value as unsaved
        Editor->>Files: Write active file
        alt Commit succeeds
            Editor->>Session: Mark saved
        else Write fails
            Editor-->>Player: Show unsaved changes and Retry
        end
    end
```

:::{depends} PositionGraph::addMove PositionKey::PositionKey PositionGraph::Node
Walk the history from the root on a candidate graph. For each UCI move, including the
opponent's, {cref}`PositionGraph::addMove` returns the existing or newly reached key.
An illegal step aborts the whole edit. Existing edges keep their order. The first four FEN
fields identify a position, so move counters do not split it. A new edge can lead to an
existing node, even back to the root. Continue along the finite history in either case.
:::

The same candidate then receives the [initial capture](#when-statistics-become-evidence) for
every position on the route. Accept the complete candidate once. An empty history changes
nothing. A route whose moves are all recorded and whose positions have no snapshot left to fill
changes nothing either. Neither triggers a write. A player who reached a recorded position by an unrecorded
route can still see its continuations. **Add line** fills the gaps in that route.

At each board change or edit, look up the current key in the working graph. Display its
outgoing moves independently of the explorer rows and mark matches by UCI move. A missing
row means no figures are available for that move. It remains playable through the same
board command as any other move. Neither a failed lookup nor a different explorer sort
order changes the recorded choices.

[REP-LINE-001](../../requirements/repertoire-editor.md#explore-and-record-decisions),
[REP-LINE-002](../../requirements/repertoire-editor.md#explore-and-record-decisions),
[REP-LINE-003](../../requirements/repertoire-editor.md#explore-and-record-decisions),
[REP-LINE-004](../../requirements/repertoire-editor.md#explore-and-record-decisions),
[REP-LINE-005](../../requirements/repertoire-editor.md#explore-and-record-decisions)

## Which continuations removal would lose

:::{depends} PositionGraph::removeMove PositionGraph::reachableWithout
Preview the selected move on a copy using {cref}`PositionGraph::removeMove`. The graph
walks from the root without the selected edge, visiting each reachable node once. It drops
the other nodes with their snapshots. This also removes disconnected cycles. Counting
incoming edges would leave those cycles behind.
:::

Compare the edge sets before and after the preview. Ask for confirmation if at least one
edge besides the selected one disappears. Losing a leaf alone needs no warning. For example,
removing **1.d4** can lose **1...Nf6** while leaving **3.Nc3** reachable through **1.c4**.
Show the additional loss before committing. Cancel drops the preview without saving.
Accept a confirmed preview only for the same working copy and revision. If either changed,
recompute the consequences before proceeding. An accepted removal uses the same autosave
operation as **Add line**.

[REP-REMOVE-001](../../requirements/repertoire-editor.md#remove-a-move),
[REP-REMOVE-002](../../requirements/repertoire-editor.md#remove-a-move)

## When statistics become evidence

:::{depends} PositionGraph::setExplorerData PositionMoves
Each recorded position can hold one {cref}`PositionMoves` snapshot with the overall results
and the ordered moves and their results. {cref}`PositionGraph::setExplorerData` replaces
data on an existing node. The editing use case decides when replacement is permitted.
:::

:::{depends} PositionGraph::removeMove PositionGraph::setExplorerData
**Initial capture.** The explorer results owner keeps the latest successful result per key for
as long as the application runs, including positions the player has left and positions visited
before the repertoire was opened. At **Add line**, visit every position on the route, from the
root to the final position. Copy the owner's result into each node that has no snapshot yet, and
leave every existing snapshot as it is. Playing the line before adding it is what gives the
owner results for its positions. A missing result stays absent until a later line through that
position, or an explicit save, supplies one. The root needs no special case, because removing
moves never removes it or its snapshot.
:::

**Revisit.** Show **Saved** whenever a snapshot exists. Keep **Live** results visibly
separate. Without a snapshot the player can still use the ordinary explorer. A late reply
can supply a future capture but cannot change a recorded node on arrival.

:::{depends} ExplorerSession src/app/session/explorer_session.cpp#store-explorer-replies src/app/session/explorer_session.cpp#answer-or-ask src/app/usecases/explore_position.cpp#match-explorer-replies LichessExplorerService::explore
The [Opening Explorer](opening-explorer.md) already keeps its results in this owner,
{cref}`ExplorerSession` in the app layer. It stores every successful reply under its position
for the application's lifetime and announces each one, and answers a request for a stored
position at once. The Lichess adapter only fetches and keeps nothing, so every refresh reaches
Lichess. The explorer use case holds no results: it asks the owner for them and passes on only
those for the current position.
:::

**Refresh and save.** **Refresh** asks the explorer port again for the displayed position.
With no cache in the adapter, the request always reaches the explorer service, so the port
needs no request identity or cache policy. Every successful reply for a position updates the
owner's result for it, in whatever order replies arrive, and the live display shows the result
for the current position. A failed request reports the error, so the result still shown is not
taken for a refreshed one, and changes neither the owner's result nor any saved snapshot. How
the error is shown is left to presentation. **Save current results** requires a successful
result for the displayed key and an existing node. Recheck both on submission, replace just
that snapshot and autosave. This is the only way to replace a snapshot that already exists.

[REP-STATS-001](../../requirements/repertoire-editor.md#preserve-the-evidence-behind-decisions),
[REP-STATS-002](../../requirements/repertoire-editor.md#preserve-the-evidence-behind-decisions),
[REP-STATS-003](../../requirements/repertoire-editor.md#preserve-the-evidence-behind-decisions),
[REP-STATS-004](../../requirements/repertoire-editor.md#preserve-the-evidence-behind-decisions)

## What travels in a .csrt file

:::{depends} PositionStats MoveData PositionGraph::Edge
The native format is one versioned JSON document. It stores the format version, colour and one
record per position key. Each record carries ordered pairs of UCI
move and target key, plus an optional snapshot. The file preserves the position and per-move
results as exact integers and the explorer's move order. Absence differs from a successful
result with zero games.
:::

The file contains no local path, credentials, navigation history or live cache. Copying
it to another installation needs no companion files. The
[Repertoire file format](../specifications/repertoire-format.md) lists the keys, how the version changes, how a
file of another version is read and how the reader validates a file. A file that fails to
open leaves the working copy as it was.

[REP-FILE-003](../../requirements/repertoire-editor.md#keep-separate-repertoires),
[REP-FILE-007](../../requirements/repertoire-editor.md#keep-separate-repertoires)

## How saves fail safely

Every accepted edit marks the working copy unsaved and starts one synchronous whole-file
write. The adapter writes a temporary file beside the destination and commits it by atomic
replacement. Never fall back to truncating the destination. A failure to create, encode,
write or commit leaves the last successful file intact. Report the path and cause, keep
**Unsaved** visible and offer **Retry**. Retry and subsequent edits write the latest complete
copy, including earlier unsaved changes. Only a successful commit clears the warning.

:::{depends} FileRepertoireRepository::save
{cref}`FileRepertoireRepository::save` already writes this way, through Qt's `QSaveFile` with its
direct-write fallback left off, and reports any failure as unwritable. Qt suggests turning the
fallback on for user documents, but in a folder that refuses new files it overwrites the
destination in place, so a failure partway would lose the last good copy.
:::

Serial writes keep completion order simple. Copying and rewriting a graph costs time and
memory proportional to its contents, including snapshots. Large files or slow disks can
pause the UI. Measure that pause on a populated repertoire before considering background
writes, which would need to track which revision finished saving.

[REP-SAVE-001](../../requirements/repertoire-editor.md#protect-the-players-work),
[REP-SAVE-002](../../requirements/repertoire-editor.md#protect-the-players-work),
[REP-SAVE-003](../../requirements/repertoire-editor.md#protect-the-players-work),
[REP-SAVE-004](../../requirements/repertoire-editor.md#protect-the-players-work)

## What works without Lichess

:::{depends} LichessExplorerService::LichessExplorerService LichessExplorerService::setAPIKey
The current default Lichess adapter stops the process when the token is missing. The
editor requires startup to succeed without credentials. Treat missing credentials as an
unavailable live explorer and make the credentials file optional in deployment.
:::

Neither opening nor saving waits for network access. A disconnected request affects the
live display alone. Recorded moves, saved evidence and local edits remain available.

[REP-FILE-008](../../requirements/repertoire-editor.md#keep-separate-repertoires)

## What verifies the design

:::{depends} TestPositionGraph::addingExistingMoveLeavesGraphUnchanged TestPositionGraph::transpositionsShareNode TestPositionGraph::keepsReachableTransposition TestPositionGraph::removesDisconnectedCycle TestPositionGraph::storesExplorerDataByKey
{ref}`TestPositionGraph <test-index-testpositiongraph>` already checks duplicate insertion,
shared positions, pruning a route while retaining a transposition, disconnected cycles and
snapshot storage by key.
:::

The following proposed checks exercise the
[acceptance criteria](../../requirements/repertoire-editor.md#acceptance-criteria).

| Scenario | Check |
| --- | --- |
| Separate files and portability (REP-AC-001, REP-AC-002) | Create two White files and a Black file. Check names, orientation, fresh history and independent choices. Edit a Save As copy, reopen it elsewhere and compare moves and counts. Close mid-line and undo on the board. |
| Deliberate recording (REP-AC-003) | Run the bishop example with a fake explorer omitting a recorded move. Follow that move, add both alternatives and both Black replies, then repeat an addition and assert no extra write. |
| Shared positions (REP-AC-004) | Use both move orders from the requirements. Compare snapshots through each, cancel removal and check no write, then confirm and reopen. Also remove a leaf and a route into a cycle. |
| Statistics (REP-AC-005) | Deliver immediate, missing, late and out-of-order replies, including two replies for one position, and check that each success updates the owner's result. Check that Refresh reaches the explorer for a position already fetched, that a failed refresh leaves the owner's result and the snapshot unchanged, and explicit replacement. Capture a line from results fetched before the repertoire was opened. Add an overlapping line that fills one gap and passes a position whose stored result differs from its snapshot, and check that only the gap changed. Remove every line and check the root keeps its snapshot. |
| Offline (REP-AC-006) | Launch without credentials and separately with the network unavailable. Read saved figures, navigate, add, remove and reopen offline. |
| Recovery (REP-AC-007) | Fail writes and commits against a known file and compare its bytes. With a fake repository, cancel each discard prompt, retry several accumulated edits, then verify confirmed discard separately. Fail Save As and check the active path. |
| Invalid files (REP-AC-008) | With unsaved work open, try truncated JSON, an unsupported version, illegal edges and an orphan cycle. Expect an error before any discard prompt and unchanged board, path and edits. |
