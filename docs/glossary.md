---
type: glossary
---

# Glossary

Look up the notation for positions and moves and the terms used for opening explorer results
and repertoires. The [repertoire editor requirements](requirements/repertoire-editor.md) describe
how players use recorded moves and saved statistics once the editor is built.

```{glossary}
engine evaluation
    A chess engine's assessment of which side stands better in a position and by how much.

explorer statistics
    The Lichess opening explorer's game counts for a {term}`position`, including White wins,
    draws and Black wins overall and for each move it lists.

FEN
    Forsyth–Edwards Notation, a single line of text that describes a {term}`position` and
    includes the half-move clock and full move number.

line
    A sequence of moves for both sides from the starting position to a particular
    {term}`position`.

live results
    In the planned repertoire editor, the {term}`explorer statistics` Lichess returns when
    the player requests current results for a {term}`position`.

position
    The arrangement of pieces on the board, the side to move, castling rights and the en
    passant target square, if any.

position key
    The identifier CSRT uses to look up a {term}`position`. It consists of the first four
    fields of its {term}`FEN`, omitting the half-move clock and full move number.

recorded move
recorded continuation
    A move kept in a {term}`repertoire` from a particular {term}`position`. It can be a move
    the player intends to play or a reply they are preparing for.

repertoire
    A named collection of opening {term}`lines <line>` prepared for White or Black. It can
    include {term}`saved statistics` for its positions.

SAN
    Standard algebraic notation, the short form for writing a chess move in a particular
    {term}`position`, such as `Nf3`, `O-O` or `e8=Q+`.

saved statistics
snapshot
    In a {term}`repertoire`, a copy of the {term}`explorer statistics` for one
    {term}`position` kept for later review.

transposition
    A {term}`position` reached by different move orders. In a repertoire those routes share the
    same recorded continuations and saved statistics.

UCI move
    A move written in Universal Chess Interface notation, with the starting and destination
    squares followed by the promotion piece if there is one. For example, `e2e4` moves a pawn
    from e2 to e4, and `e7e8q` promotes it to a queen.

win rate
    The fraction of games that a side won from a {term}`position` or after playing a
    particular move from it, in the games counted by the explorer.

working copy
    In the repertoire editor, the open {term}`repertoire` held in memory, including any edits
    pending a successful save.
```
