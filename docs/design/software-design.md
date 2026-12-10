---
type: group
---

# Software design

These pages describe how individual parts of ChessStrategyReviewTool (CSRT) work or are intended to work. They follow calls and notifications through the layers, identify which components own, store or cache data, and show the tests that verify the behaviour. Code excerpts let you read about a design alongside its implementation.

For page outlines and maintenance rules, see
[Feature design pages](../conventions/documentation/feature-design-pages.md),
[Component design pages](../conventions/documentation/component-design-pages.md) and
[Specification pages](../conventions/documentation/specification-pages.md).

Every page references the code it describes, down to the function or marked lines each passage relies on. When that code changes, the `docs_refs` test fails until the page has been reviewed against it. [Code references](../conventions/documentation/code-references.md) explains how to write the references and how a page is reviewed.

The [Architecture overview](../architecture/architecture-overview.md) and [Layering design](../architecture/layering-design.md) set out the rules for layers, dependencies and ownership of shared state. Software design pages link to those rules where they apply.

## Features

- [Chessboard](features/chessboard.md) describes how users play moves and draw arrows, how the board shares the current position, and how the graphics view displays it.
- [Opening Explorer](features/opening-explorer.md) follows Lichess statistics to the table and summary and shows how a row click plays a move.
- [Repertoire editor](features/repertoire-editor.md) explains how a player records a line, keeps statistics and recovers from a failed save.

## Components

- [Board and notation](components/board-and-notation.md) explains legal moves, undo, FEN loading and checked notation values.
- [Session](components/session.md) owns the current position and its arrows and announces changes to both.
- [ExplorerSession](components/explorer-session.md) owns opening statistics and tracks pending lookups by position.

## Specifications

- [Repertoire file format](specifications/repertoire-format.md) outlines what a `.csrt` file contains, how its version changes and how a file of another version is read.

```{toctree}
:hidden:

features/chessboard
features/opening-explorer
features/repertoire-editor
components/board-and-notation
components/session
components/explorer-session
specifications/repertoire-format
```
