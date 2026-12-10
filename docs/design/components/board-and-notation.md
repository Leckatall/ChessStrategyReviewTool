---
type: component-design
status: built
code-refs:
  csrt::application::Session::board: f37463092efb
  csrt::domain::Board: fbd3d03e06a9
  csrt::domain::Board::Board: 6ab0284e354c
  csrt::domain::Board::Impl: 87db5700677a
  csrt::domain::Board::Impl::PlayedMove: 26501633b542
  csrt::domain::Board::Impl::playMove: 1650df91b8c8
  csrt::domain::Board::Impl::undoMove: e7cdbf9bd2e5
  csrt::domain::Board::Impl::updateLegalMoves: d61a97367aae
  csrt::domain::Board::fen: '969523363151'
  csrt::domain::Board::history: 3168e9e5385d
  csrt::domain::Board::legalMovesBetween: 897c468ec32c
  csrt::domain::Board::legalTargetsFrom: 5542438dd9be
  csrt::domain::Board::playMove: dc541a6fc25c
  csrt::domain::Board::setFen: cace7bd4bad0
  csrt::domain::Board::undoLastMove: 7a096ec0ec54
  csrt::domain::FEN: 62e866644290
  csrt::domain::FEN::FEN: 2fac3d1d69da
  csrt::domain::FEN::isValid: 622dc18bd531
  csrt::domain::FILE_COUNT: ac87fa19dbeb
  csrt::domain::RANK_COUNT: abf92fc44596
  csrt::domain::SQUARE_COUNT: ab72d2af94a5
  csrt::domain::Square: 8406789a7d67
  csrt::domain::UCIMove: 5db2684d6b92
  csrt::domain::UCIMove::UCIMove: c46384d1dc17
  csrt::domain::UCIMove::isValid: c5d627e369d6
  src/domain/chess/board.cpp#load-fen: cace7bd4bad0
---

# Board and notation

:::{depends} domain::Board
{cref}`domain::Board` holds a chess position, answers questions about legal moves and lets
callers play and undo them. Checked notation values carry positions, moves and squares across
the domain boundary.
:::

## State and invariants

:::{depends} Board::Board Board::Impl::updateLegalMoves Board::Impl::playMove Board::Impl::undoMove src/domain/chess/board.cpp#load-fen Board::history
A new board starts at the standard opening position. It keeps a legal-move list and a map of
target squares keyed by origin square. It rebuilds both when a move is played or undone and
when a FEN is loaded successfully. The history lists moves in UCI notation, oldest first,
since the starting position or most recent successful load.
:::

### Checked notation

:::{depends} domain::Square FILE_COUNT RANK_COUNT SQUARE_COUNT domain::UCIMove UCIMove::isValid domain::FEN FEN::isValid

| Value | What callers can rely on |
| --- | --- |
| {cref}`domain::Square` | A square on the board, from index 0 at a1 to index 63 at h8. Its file and rank are zero-based. Use an optional square when a square may be absent. The same header defines {cref}`FILE_COUNT`, {cref}`RANK_COUNT` and {cref}`SQUARE_COUNT`. |
| {cref}`UCIMove` | Two square names with an optional promotion letter, such as `e2e4` or `e7e8q`. The caller can read the squares and promotion separately. Legality depends on the current position. |
| {cref}`FEN` | The stored FEN text, with a checked field layout. The chess library separately decides whether it can load the position. |

:::

## Operations and notifications

:::{depends} Board::legalTargetsFrom Board::legalMovesBetween
{cref}`Board::legalTargetsFrom` returns the squares a piece may move to. For castling, the
target is the participating rook's square. {cref}`Board::legalMovesBetween` looks up that same
pair of squares and returns the king's two-square move in UCI, such as `e1g1`. For a pawn
promotion, it returns a move for each legal promotion piece.
:::

:::{depends} Board::playMove Board::Impl::playMove Board::fen Board::undoLastMove src/domain/chess/board.cpp#load-fen
{cref}`Board::playMove` converts the UCI move and checks the exact library move against the
legal list before applying it. After a successful move, {cref}`Board::fen` includes an en
passant target only if the next player can legally capture there. {cref}`Board::undoLastMove`
restores the previous position and removes the last history entry. A successful
{cref}`Board::setFen` replaces the position and starts a fresh history. These calls complete
synchronously. Applications that need notifications use an owner such as the [Session](session.md).
:::

## Collaborators

:::{depends} Board::Impl Session::board
The app-layer [Session](session.md) holds the board used by the Chessboard and Opening Explorer.
The board implements its rules through the chess library and exposes domain values. For
interfaces, see the [Board API](../../api/domain/board.md) and
[Notation API](../../api/domain.md#notation).
:::

## Failure behaviour

:::{depends} FEN::FEN UCIMove::UCIMove domain::Square Board::Impl::playMove Board::undoLastMove src/domain/chess/board.cpp#load-fen
Malformed FEN and UCI text, and out-of-range or malformed squares, are rejected with
`std::invalid_argument` when constructing a value. An illegal move or an undo with empty
history returns false without changing the position or its history. A rejected FEN load also
returns false. The board restores a saved copy of the library state because a failed load can
partly change the position and clear the library's undo record. The caller can still read the
previous legal moves and undo the moves already played.
:::

## Tests

{ref}`TestBoard <test-index-testboard>` covers legal-move lookup, play, undo, history and FEN
loads. The notation suites are {ref}`TestFen <test-index-testfen>`,
{ref}`TestUciMove <test-index-testucimove>` and {ref}`TestSquare <test-index-testsquare>`.

## Design decisions

:::{depends} domain::Board Board::Impl
The board is movable and keeps its library state in a private implementation defined in the
source file. This keeps the library's types and header out of the public interface.
[ADR-0007](../../adr/0007-keep-the-chess-library-inside-the-domain.md) records the alternatives
and their trade-offs.
:::

:::{depends} domain::FEN domain::UCIMove
FEN and UCI values keep their text private so callers cannot alter it after validation.
:::

:::{depends} Board::Impl::PlayedMove Board::history Board::undoLastMove
Each history entry stores both the UCI move for callers and the library move for undo. The
library encodes castling, promotion and en passant using the position before the move. Undo
therefore needs the saved encoding.
:::
