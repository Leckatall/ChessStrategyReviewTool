# Opening Explorer
<show-structure depth="2"/>

The Opening Explorer shows which moves were played from the current board position in the Lichess database and how those games scored. Clicking a move in the table plays it on the board.

## How statistics reach the table {id="request-flow"}

When `Session` announces a position change, `ExplorerViewModel` reads the current FEN and requests its statistics through `ExplorePosition`, the use case exposed to presentation.

```mermaid
C4Dynamic
    Container_Boundary(desktop, "CSRT desktop app") {
        Component(view, "ExplorerViewModel", "View model")
        Component(table, "TableModel", "Item model")
        Component(adapter, "LichessExplorerService", "Data adapter")
        Component(session, "Session", "App session")
        Component(explore, "ExplorePosition", "Use case")
    }

    Rel(session, view, "positionChanged")
    Rel(view, explore, "explore(fen)")
    Rel(explore, adapter, "explore(fen)", "OpeningExplorer port")
    Rel(adapter, explore, "explored(position)")
    Rel(explore, view, "explored(position)")
    Rel(view, table, "setPosition()")

    UpdateElementStyle(view, $bgColor="#195781")
    UpdateElementStyle(table, $bgColor="#195781")
    UpdateElementStyle(adapter, $bgColor="#195781")
    UpdateElementStyle(session, $bgColor="#195781")
    UpdateElementStyle(explore, $bgColor="#195781")

    UpdateRelStyle(session, view, $offsetX="-125")
    UpdateRelStyle(view, explore, $offsetX="-34", $offsetY="-41")
    UpdateRelStyle(explore, view, $offsetX="-98", $offsetY="18")
    UpdateRelStyle(explore, adapter, $offsetX="5", $offsetY="24")
    UpdateRelStyle(adapter, explore, $offsetX="-108", $offsetY="-24")
    UpdateRelStyle(view, table, $offsetX="-45", $offsetY="-16")
    UpdateLayoutConfig($c4ShapeInRow="3", $c4BoundaryInRow="1")
```

`ExplorePosition` records the FEN before calling `OpeningExplorer` so it can handle a reply during the call. It forwards a result or error only if the reply matches the most recently requested FEN. On success, the view model fills the table through `TableModel::setPosition`. See `src/app/usecases/explore_position.cpp` and `src/presentation/viewmodels/explorer_viewmodel.cpp`.

`OpeningExplorer` is the driven port owned by the app layer. The composition root supplies `LichessExplorerService` as its runtime implementation. The adapter serves a cached result or fetches and parses the statistics from Lichess. See `src/main/composition_root.cpp` and `src/app/ports/opening_explorer.h`.

## What the cache stores {id="cache"}

A lookup asks for one position. Its `PositionMoves` result holds the position's FEN, its game statistics, and a list of immediate moves with their own statistics. The Lichess adapter stores each fetched result under that position's `PositionKey`. Playing a listed move leads to a new position with its own cache lookup. See `src/domain/types/position/position_moves.h`.

The cache key ignores the halfmove and fullmove counters so equivalent positions can share a result. On a hit, the adapter fills in the exact FEN from the new request and emits `explored` before `explore()` returns. Using the exact FEN lets `ExplorePosition` match the reply to the current request. See `src/data/explorer/lichess_explorer_service.cpp` and `src/domain/types/position/position_key.h`.

## What the tests verify {id="test-coverage"}

`tests/unit/app/test_explore_position.cpp` runs `ExplorePosition` with an in-memory `FakeOpeningExplorer`. The fake records requests and lets each test deliver replies and errors at controlled times.

| Functionality tested | Test case |
| --- | --- |
| Forward the exact requested FEN to the port once. | `forwardsRequestToPort` |
| On success, publish the current FEN and its position and move statistics once, with no error. | `publishesReplyToLatestRequest` |
| Ignore a successful reply for an earlier FEN and publish the reply for the current FEN. | `dropsReplyToEarlierRequest` |
| Publish the error message for the current FEN once, with no result. | `publishesFailureOfLatestRequest` |
| Ignore an error for an earlier FEN. | `dropsFailureOfEarlierRequest` |
| Publish a matching reply that the port emits before `OpeningExplorer::explore()` returns. | `publishesReplyDeliveredDuringRequest` |

From the repository root, build and run the focused suite.

```powershell
cmake --build --preset debug --target test_explore_position
ctest --preset debug -R '^test_explore_position$'
```
