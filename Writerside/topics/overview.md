# ChessStrategyReviewTool

<show-structure depth="2"/>

ChessStrategyReviewTool (CSRT) is a desktop tool for building, reviewing and studying your chess opening repertoire.

> **Status: early development.** Today you can play moves on the board and see win rates from the Lichess opening explorer for the current position. The rest of this topic describes what CSRT is for, not what is finished.
{style="note"}

## What CSRT is for {id="what-csrt-is-for"}

### Build {id="build"}

Create repertoires for White or Black. A repertoire records the moves you intend to play and the replies you expect to meet, as a tree of positions. Repertoires are saved so you can come back to them.

### Review {id="review"}

Check each position in a repertoire against how it is actually played. Move statistics from the Lichess opening explorer show how often each move is chosen and how it scores.

### Study and practice {id="study-and-practice"}

Drill your repertoire by playing through its lines, so that you remember them at the board.

### Engine integration {id="engine-integration"}

Plug in a chess engine of your choice to look deeper than the statistics:

- **Find tricky lines:** positions where the natural reply is a mistake, which are worth adding to a repertoire or preparing against.
- **Check soundness:** flag moves whose win rate makes them look better than they are.

## Key concepts {id="key-concepts"}

Repertoire
: A named collection of opening lines for one side, stored as a tree of positions.

Position
: A board state in a repertoire, identified by its FEN. Different move orders can reach the same position.

FEN
: Forsyth–Edwards Notation, a one-line text description of a chess position.

Explorer statistics
: Results from the Lichess opening explorer for a position: each move played there, how often it was played, and how often it won, drew or lost.

Win rate and engine evaluation
: A win rate is how a move has scored in practice. An engine evaluation is how good the move is on the board. They often disagree: a move can score well because opponents rarely find the refutation.

## Further reading {id="further-reading"}

- [](architecture-overview.md): the broad shape of CSRT as a hexagonal (ports and adapters) architecture.
- [](layering-design.md): how the code is divided into layers and where each kind of code belongs.
- Architecture decisions: the decisions behind that design, recorded as ADRs, starting with [ADR-0001](0001-organise-csrt-into-layers-whose-dependencies-point-inward.md).
