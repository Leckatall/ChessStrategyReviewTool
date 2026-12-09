# Software design

These pages describe how individual parts of ChessStrategyReviewTool (CSRT) work or are intended to work. They follow calls and notifications through the layers, identify which components own, store or cache data, and show the tests that verify the behaviour. Code excerpts let you read about a design alongside its implementation.

Every page references the code it describes, down to the function or marked lines each passage relies on. When that code changes, the `docs_refs` test fails until the page has been reviewed against it. [Code references](../conventions/code-references.md) explains how to write the references and how a page is reviewed.

The [Architecture overview](../architecture/architecture-overview.md) and [Layering design](../architecture/layering-design.md) set out the rules for layers, dependencies and ownership of shared state. Software design pages link to those rules where they apply.

## Status of a page

A page without a status note describes code that is built. A proposed design opens with a note headed **Status: proposed**. A partly built design opens with a note headed **Status: partly built**.

## Pages

- [Repertoire editor](repertoire/repertoire-editor.md) explains how a player records a line, keeps statistics and recovers from a failed save.
- [Repertoire file format](repertoire/repertoire-format.md) outlines what a `.csrt` file contains, how its version changes and how a file of another version is read.
- [Opening Explorer](opening-explorer.md) explains how the table and summary display statistics from Lichess, how clicking a row plays a move, and how the lookup, cache and widgets are tested.
- [Chessboard](chessboard.md) describes how users play moves and draw arrows, how the board shares the current position, and how the graphics view displays it.

```{toctree}
:hidden:

repertoire/repertoire-editor
repertoire/repertoire-format
opening-explorer
chessboard
```
