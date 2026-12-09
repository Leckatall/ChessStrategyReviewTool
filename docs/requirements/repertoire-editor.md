---
status: proposed
---

# Repertoire editor

**Proposed for the first release of the editor.** A player can record what they intend to play
against particular replies, then return to those decisions and the statistics behind them in
another session.

## Why this is useful

Today a player can try moves on the board, undo them and consult the Lichess opening explorer.
After exploring several alternatives, the player needs a way to distinguish the lines they chose
from the ones they merely tried. The project owner's goal is to pick up that work later without
reconstructing it or keeping a separate record.

For example, a player preparing White already has **1.e4 e5** in their repertoire. They try
**2.Nf3 Nc6 3.Bc4**, take back the bishop move and play **3.Bb5**. They choose **Add line** once.
Next time they open the file, they can follow the recorded moves to **3.Bb5** and see the
statistics they had available when they chose it. The experiment with **3.Bc4** stays out of
the repertoire unless they deliberately add it too.

## Requirements

### Keep separate repertoires

| Id | Requirement |
| --- | --- |
| REP-FILE-001 | A player can create an empty repertoire for White or Black at a local file location of their choice. The filename supplies its name. |
| REP-FILE-002 | A player can keep multiple independent repertoires for the same colour. |
| REP-FILE-003 | Opening a native repertoire file restores the recorded moves, colour and saved statistics, including when the player copies the file to another installation. |
| REP-FILE-004 | Each time a repertoire opens, the board starts at the initial chess position with the repertoire's colour at the bottom. |
| REP-FILE-005 | **Save As** creates an independent copy at the chosen location. |
| REP-FILE-006 | Closing a repertoire returns the player to ordinary board exploration. |
| REP-FILE-007 | If a file is invalid or incompatible, the editor reports the failure and leaves the current repertoire and its unsaved changes intact. |
| REP-FILE-008 | Without an internet connection the player can open, navigate, edit and save repertoires and read previously saved statistics. |

Players can rename, move, back up or delete closed files using the operating system.

### Explore and record decisions

| Id | Requirement |
| --- | --- |
| REP-LINE-001 | Playing and undoing moves leaves the repertoire unchanged, including when the player explores beyond the recorded lines. |
| REP-LINE-002 | **Add line** records every missing move on the path from the starting position to the current position, including the opponent's moves. Adding the same line again creates no duplicates. |
| REP-LINE-003 | A position can have several recorded moves for the player or several replies for the opponent. |
| REP-LINE-004 | At each position the player can identify and follow recorded continuations alongside the explorer, even when a recorded move is absent from the explorer results. |
| REP-LINE-005 | Move orders that reach the same position share its continuations and saved statistics. Edits there apply through every move order within that repertoire. |

### Remove a move

| Id | Requirement |
| --- | --- |
| REP-REMOVE-001 | Removing a move also removes the positions and their statistics that can no longer be reached from the start. Positions reachable by another recorded route survive. |
| REP-REMOVE-002 | If removal would also delete further continuations, the editor warns the player and asks for confirmation. Cancelling leaves the repertoire intact. |

### Preserve the evidence behind decisions

| Id | Requirement |
| --- | --- |
| REP-STATS-001 | When adding a line, the editor saves the available Lichess move statistics for each position on the line that has no saved statistics yet, including the starting and final positions. Missing statistics never prevent adding the line. |
| REP-STATS-002 | Revisiting a position shows its saved statistics when present. Exploring or adding another line through that position leaves the saved values intact. |
| REP-STATS-003 | The player can request current statistics for the position and distinguish the live results from the saved ones. |
| REP-STATS-004 | Only an explicit choice to save the current results for that position replaces its saved statistics. A failed request leaves any previous statistics intact. |

### Protect the player's work

| Id | Requirement |
| --- | --- |
| REP-SAVE-001 | The editor automatically saves each repertoire change to the active file. |
| REP-SAVE-002 | A failed save leaves the last successfully saved file intact. |
| REP-SAVE-003 | After a failed save, the editor keeps the changes in memory, visibly marks them as unsaved and lets the player retry. |
| REP-SAVE-004 | Before closing the application or replacing or closing a repertoire with unsaved changes, the editor requires confirmation to discard them. Cancelling keeps the work open. |

## Scope limits

The first release uses position-by-position navigation. It excludes a full move tree, study
drills, coverage analysis, engine analysis and conversion to or from other formats such as PGN.
Opening a repertoire always starts a fresh navigation session.

## Evidence of success

The project owner uses the editor to maintain a real opening repertoire across several sessions.
After time away, they can find the replies they prepared for, identify their chosen moves and
consult the saved evidence without repeating the original research or relying on separate notes.

## Acceptance criteria

| Id | Title | Criteria |
| --- | --- | --- |
| REP-AC-001 | Separate files | Create two White files and one Black file. Check their names and empty starting positions. Record a different line in each, switch between them and check the starting position, orientation and distinct choices. Close the last file and continue exploring freely. Covers REP-FILE-001, REP-FILE-002, REP-FILE-004, REP-FILE-006. |
| REP-AC-002 | Portability | Use **Save As** on a populated repertoire. Edit the copy, close without a manual save and transfer it to another installation. Check the colour, edited lines and saved statistics there. Reopen the original and verify it still contains the earlier choices. Covers REP-FILE-003, REP-FILE-005, REP-SAVE-001. |
| REP-AC-003 | Deliberate recording | Follow the bishop example above. Check that only **3.Bb5** appears after adding the line twice. Add **3.Bc4** separately and add **1.e4 c5**. Follow both Black replies and both bishop moves from their respective positions, including with an explorer result that omits a recorded move. Covers REP-LINE-001, REP-LINE-002, REP-LINE-003, REP-LINE-004. |
| REP-AC-004 | Shared positions | Record **1.d4 Nf6 2.c4 e6** and **1.c4 e6 2.d4 Nf6**. Add **3.Nc3** through one route and check the move and statistics through the other. In a file containing just these lines, remove **1.d4**. Cancel at the warning and check both lines, then confirm on a second attempt. Only the **1.c4** route remains, with **3.Nc3** and the shared statistics intact. Covers REP-LINE-005, REP-REMOVE-001, REP-REMOVE-002. |
| REP-AC-005 | Statistics | Add a line with statistics available at some positions only. Reopen it and check each position. Make statistics available for a position that has none and different live results for one that has some, then add an overlapping line through both. Check that the first position gains statistics and the second keeps its saved values. Explicitly save the new results, reopen and verify that only the chosen position changed. Repeat with a failed request and verify that the saved results survive. Covers REP-STATS-001, REP-STATS-002, REP-STATS-003, REP-STATS-004. |
| REP-AC-006 | Offline use | Start offline, open a file, consult saved statistics, add a line and remove another. Reopen while still offline and verify both edits. Covers REP-FILE-008. |
| REP-AC-007 | Save recovery | Prevent writes to a saved file and add a line. Check the warning, the in-memory line and the unchanged file. Try closing, switching files and quitting. Cancel each prompt and verify the line remains. Restore write access, retry and reopen to verify the line was saved. Repeat the failure and confirm discard to verify the last saved version survives. Covers REP-SAVE-002, REP-SAVE-003, REP-SAVE-004. |
| REP-AC-008 | Invalid files | With an unsaved edit present, try opening a damaged file and a file in an unsupported version. Check for an error each time and verify the original repertoire still contains the edit. Covers REP-FILE-007. |
