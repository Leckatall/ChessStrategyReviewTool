---
type: product-overview
---

# ChessStrategyReviewTool

ChessStrategyReviewTool (CSRT) is a desktop tool for building, reviewing and studying your chess opening repertoire.

CSRT is in early development. Today you can play and undo moves on the board and see win rates from the Lichess opening explorer for the current position. Repertoire editing, storage and practice are planned.

## What CSRT is for

### Build

Create and save repertoires for White or Black. A repertoire records the moves you intend to play and the replies you expect to meet.

### Review

Check each position in a repertoire against how it is actually played. Move statistics from the Lichess opening explorer show how often each move is chosen and how it scores.

### Study and practice

Drill your repertoire by playing through its lines, so that you remember them at the board.

### Engine integration

Plug in a chess engine of your choice to look deeper than the statistics:

- **Find tricky lines:** positions where the natural reply is a mistake, which are worth adding to a repertoire or preparing against.
- **Check soundness:** flag moves whose win rate makes them look better than they are.

## Key concepts

Repertoire
: A named collection of opening lines for one side.

Position
: A board state in a repertoire, identified by its FEN. Different move orders can reach the same position.

FEN
: Forsyth–Edwards Notation, a one-line text description of a chess position.

Explorer statistics
: Results from the Lichess opening explorer for a position: each move played there, how often it was played, and how often it won, drew or lost.

Win rate and engine evaluation
: A win rate is how a move has scored in practice. An engine evaluation is how good the move is on the board. They often disagree: a move can score well because opponents rarely find the refutation.

## Further reading

- [Architecture overview](architecture/architecture-overview.md): the broad shape of CSRT as a hexagonal (ports and adapters) architecture.
- [Layering design](architecture/layering-design.md): how the code is divided into layers and where each kind of code belongs.
- [Repertoire editor](requirements/repertoire-editor.md) defines what the first release of the editor should let players do.
- [Software design](design/software-design.md) explains how individual parts of CSRT work or are intended to work, with the code and tests behind them.
- [Test index](testing/test-index.md) lists every test and what it checks, from the tests' doc comments.
- [Architecture decisions](architecture/architecture-decisions.md): the decisions behind that design, recorded as ADRs, starting with [ADR-0001](adr/0001-organise-csrt-into-layers-whose-dependencies-point-inward.md).
- Find the rules for writing and checking these pages in [Writing documentation](conventions/documentation/documentation-conventions.md).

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
:maxdepth: 2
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
:caption: API reference
:maxdepth: 2
:hidden:

api/domain
api/app
```
