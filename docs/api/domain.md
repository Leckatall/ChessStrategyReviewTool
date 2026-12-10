---
type: api-reference
---

# Domain layer

The domain layer, in `src/domain/` (namespace `csrt::domain`), holds the board, squares, FEN, UCI moves, position keys, opening explorer statistics, colours, and repertoires with their position graphs. It is plain C++ with no I/O, and it keeps the chess library to itself ([ADR-0007](../adr/0007-keep-the-chess-library-inside-the-domain.md)). The [Layering design](../architecture/layering-design.md) explains where it sits among the other layers.

These pages are generated from the doc comments in the layer's headers, one page per header. The [comments convention](../conventions/documentation/comments.md) says how to write them.

## Chess

- [Board](domain/board.md): a position, the moves played to reach it and its legal moves.
- [PieceType and PieceData](domain/piece.md): the kinds of chess piece, and a piece standing on a square.
- [Moves](domain/moves.md): where a move leads and how it is written.

## Notation

- [Arrow](domain/arrow.md): arrows drawn on the board, and what each is for.
- [Square](domain/square.md): a square of the chess board, and the board's dimensions.
- [Colour](domain/colour.md): the two sides of a chess game.
- [FEN](domain/fen.md): a chess position written in Forsyth–Edwards Notation.
- [UCIMove](domain/uci-move.md): a chess move written in UCI notation.
- [PositionKey](domain/position-key.md): the identity of a position, whatever move number it is reached at.

## Explorer

- [PositionStats](domain/position-stats.md): the results of the games that reached a position.
- [MoveData](domain/move-data.md): a move the opening explorer lists for a position.
- [PositionMoves](domain/position-moves.md): what the opening explorer reports for one position.

## Repertoire

- [Repertoire](domain/repertoire.md): a player's repertoire for one side.
- [PositionGraph](domain/position-graph.md): the positions and moves of a chess repertoire.

```{toctree}
:hidden:

domain/board
domain/piece
domain/moves
domain/arrow
domain/square
domain/colour
domain/fen
domain/uci-move
domain/position-key
domain/position-stats
domain/move-data
domain/position-moves
domain/repertoire
domain/position-graph
```
