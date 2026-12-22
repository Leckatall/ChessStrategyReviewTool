---
type: product-overview
---

# ChessStrategyReviewTool

ChessStrategyReviewTool (CSRT) is a desktop tool for building, reviewing and studying your chess
opening {term}`repertoire`.

Today you can play and undo moves, flip the board, and draw arrows on it. The Lichess opening
explorer shows game results for the current position, including each listed move's popularity
and win rates. Click a row in the explorer table to play that move. The
[File menu](design/features/repertoire-editor.md#open-a-repertoire) lets you create, open,
copy and close repertoire files. Recording lines, practice and engine integration are planned.

## What CSRT is for

### Build

Save the moves you intend to play and the replies you want to prepare for.

### Review

Compare your opening choices against games played from the same positions.

### Study and practice

Drill your repertoire by playing through its lines, so that you remember them at the board.

### Engine integration

With a chess engine of your choice, CSRT will find positions where the natural reply is a
mistake, so you can prepare for those lines. It will also flag moves with high win rates that
lead to positions the engine judges unfavourable for the side that played them.

## Key concepts

When you play through an opening {term}`line`, the explorer uses a {term}`position key` derived
from the current {term}`position`'s {term}`FEN` to look up {term}`explorer statistics`.

In the planned editor, a {term}`transposition` lets you return to the same
{term}`recorded continuations <recorded continuation>` through different lines. You can revisit
the evidence behind a choice in the repertoire's {term}`saved statistics` and compare it with
{term}`live results` from the explorer.

A move can have a high {term}`win rate` because opponents rarely find its refutation. An
{term}`engine evaluation` can help you test how the move holds up against stronger replies.

## Further reading

- The [Architecture overview](architecture/architecture-overview.md) explains how CSRT uses ports and adapters.
- The [Layering design](architecture/layering-design.md) explains where each kind of code belongs.
- [Repertoire editor](requirements/repertoire-editor.md) defines what the first release of the editor should let players do.
- [Software design](design/software-design.md) explains how individual parts of CSRT work or are intended to work, with the code and tests behind them.
- [Test index](testing/test-index.md) lists every test and what it checks, from the tests' doc comments.
- The design decisions are recorded in [Architecture decisions](architecture/architecture-decisions.md),
  starting with [ADR-0001](adr/0001-organise-csrt-into-layers-whose-dependencies-point-inward.md).
- Find the rules for writing and checking these pages in [Writing documentation](conventions/documentation/documentation-conventions.md).
- Look up CSRT's notation and terminology in the [Glossary](glossary.md).

```{toctree}
:maxdepth: 3
:hidden:

Architecture <architecture/architecture-overview>
```

```{toctree}
:caption: Product requirements
:maxdepth: 1
:hidden:

requirements/repertoire-editor
```

```{toctree}
:maxdepth: 3
:hidden:

Software design <design/software-design>
```

```{toctree}
:maxdepth: 1
:hidden:

Test index <testing/test-index>
```

```{toctree}
:caption: Conventions
:maxdepth: 2
:hidden:

Writing documentation <conventions/documentation/documentation-conventions>
conventions/coding-style
conventions/composing-widgets
```

```{toctree}
:maxdepth: 1
:hidden:

Glossary <glossary>
```

```{toctree}
:caption: API reference
:maxdepth: 2
:hidden:

api/domain
api/app
api/presentation
```
