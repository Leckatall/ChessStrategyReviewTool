# Domain layer

The domain layer, in `src/domain/` (namespace `csrt::domain`), holds the board, squares, FEN, UCI moves, position keys, opening explorer statistics and the position graph. It is plain C++ with no I/O, and it keeps the chess library to itself ([ADR-0007](../adr/0007-keep-the-chess-library-inside-the-domain.md)). The [Layering design](../architecture/layering-design.md) explains where it sits among the other layers.

This page is generated from the doc comments in the layer's headers. The [comments convention](../conventions/comments.md) says how to write them.

## Chess

```{doxygenclass} csrt::domain::Board
```

```{doxygenenum} csrt::domain::PieceType
```

```{doxygenstruct} csrt::domain::PieceData
```

```{doxygenfunction} csrt::domain::san
```

```{doxygenfunction} csrt::domain::positionAfter
```

## Notation

```{doxygenstruct} csrt::domain::Arrow
```

```{doxygenclass} csrt::domain::Square
```

```{doxygenvariable} csrt::domain::FILE_COUNT
```

```{doxygenvariable} csrt::domain::RANK_COUNT
```

```{doxygenvariable} csrt::domain::SQUARE_COUNT
```

```{doxygenclass} csrt::domain::FEN
```

```{doxygenclass} csrt::domain::UCIMove
```

```{doxygenclass} csrt::domain::PositionKey
```

## Explorer

```{doxygenstruct} csrt::domain::PositionStats
```

```{doxygenstruct} csrt::domain::MoveData
```

```{doxygenstruct} csrt::domain::PositionMoves
```

## Repertoire

```{doxygenclass} csrt::domain::PositionGraph
```
