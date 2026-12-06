# Opening Explorer

The Opening Explorer shows which moves were played from the current board position in the Lichess database and how those games scored. Clicking a move in the table plays it on the board.

## How statistics reach the table

When `Session` emits `positionChanged`, `ExplorerViewModel` reads the current FEN and requests its statistics through `ExplorePosition`, the use case exposed to presentation.

```{literalinclude} ../../src/presentation/viewmodels/explorer_viewmodel.cpp
:language: cpp
:start-after: "[docs: request-position-statistics]"
:end-before: "[/docs: request-position-statistics]"
:dedent:
```

Follow the numbered arrows for a successful lookup. Solid arrows are calls and dashed arrows are notifications. Steps 3 and 4 cross the App–Data boundary through the same `OpeningExplorer` port.

```{image} opening-explorer/opening-explorer-request-flow.svg
:alt: The app session notifies the presentation view model, which requests stats from the app use case. The lookup and result cross the OpeningExplorer port between App and Data. The use case forwards the matching result, and the view model updates the table.
:class: only-light
```

```{image} opening-explorer/opening-explorer-request-flow-dark.svg
:alt: The app session notifies the presentation view model, which requests stats from the app use case. The lookup and result cross the OpeningExplorer port between App and Data. The use case forwards the matching result, and the view model updates the table.
:class: only-dark
```

`ExplorePosition` records the FEN before calling `OpeningExplorer::explore(fen)` so it can handle a reply during the call. It forwards a result or error only if the reply matches the most recently requested FEN.

```{literalinclude} ../../src/app/usecases/explore_position.cpp
:language: cpp
:start-after: "[docs: match-explorer-replies]"
:end-before: "[/docs: match-explorer-replies]"
:dedent:
```

On success, `ExplorePosition` forwards `explored(position)` to the view model, which fills the table through `TableModel::setPosition`.

```{literalinclude} ../../src/presentation/viewmodels/explorer_viewmodel.cpp
:language: cpp
:start-after: "[docs: update-explorer-table]"
:end-before: "[/docs: update-explorer-table]"
:dedent:
```

`OpeningExplorer` is the driven port owned by the app layer. The composition root supplies `LichessExplorerService` as its runtime implementation. The adapter serves a cached result or fetches and parses the statistics from Lichess. See `src/main/composition_root.cpp` and `src/app/ports/opening_explorer.h`.

The simplified port declaration shows the lookup method and both reply signals.

```cpp
class OpeningExplorer : public QObject {
    Q_OBJECT

public:
    virtual void explore(const domain::FEN &fen) = 0;

signals:
    void explored(const csrt::domain::PositionMoves &position);
    void failed(const csrt::domain::FEN &fen, const QString &message);
};
```

## What the cache stores

A lookup asks for one position. Its `PositionMoves` result holds the position's FEN, its game statistics, and a list of immediate moves with their own statistics. The Lichess adapter stores each fetched result under that position's `PositionKey`. Playing a listed move leads to a new position with its own cache lookup. See `src/domain/types/position/position_moves.h`.

The cache key ignores the halfmove and fullmove counters so equivalent positions can share a result. On a hit, the adapter fills in the exact FEN from the new request and emits `explored` before `explore()` returns. Using the exact FEN lets `ExplorePosition` match the reply to the current request. See `src/data/explorer/lichess_explorer_service.cpp` and `src/domain/types/position/position_key.h`.

```{literalinclude} ../../src/data/explorer/lichess_explorer_service.cpp
:language: cpp
:start-after: "[docs: reply-from-cache]"
:end-before: "[/docs: reply-from-cache]"
:dedent:
```

## What the tests verify

`tests/unit/app/test_explore_position.cpp` runs `ExplorePosition` with an in-memory `FakeOpeningExplorer`. The fake records requests and lets each test deliver replies and errors at controlled times.

| Functionality tested | Test case |
| --- | --- |
| Forward the exact requested FEN to the port once. | `forwardsRequestToPort` |
| On success, publish the current FEN and its position and move statistics once, with no error. | `publishesReplyToLatestRequest` |
| Ignore a successful reply for an earlier FEN and publish the reply for the current FEN. | `dropsReplyToEarlierRequest` |
| Publish the error message for the current FEN once, with no result. | `publishesFailureOfLatestRequest` |
| Ignore an error for an earlier FEN. | `dropsFailureOfEarlierRequest` |
| Publish a matching reply that the port emits before `OpeningExplorer::explore()` returns. | `publishesReplyDeliveredDuringRequest` |

```{literalinclude} ../../tests/unit/app/test_explore_position.cpp
:language: cpp
:start-after: "[docs: test-reply-during-request]"
:end-before: "[/docs: test-reply-during-request]"
:dedent:
```

From the repository root, build and run the focused suite.

```powershell
cmake --build --preset debug --target test_explore_position
ctest --preset debug -R '^test_explore_position$'
```
