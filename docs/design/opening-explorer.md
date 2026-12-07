---
code-refs:
  csrt::application::ExplorePosition: d456ef19836d
  csrt::application::ExplorePosition::explored: 3091c6140e5e
  csrt::application::OpeningExplorer: 178733c89a6d
  csrt::application::OpeningExplorer::explore: 4e2a874908ea
  csrt::application::OpeningExplorer::explored: 365aff18964d
  csrt::application::Session: 2973217b46b2
  csrt::application::Session::positionChanged: 678d942fbde4
  csrt::data::LichessExplorerService: e5ab957a1a30
  csrt::data::LichessExplorerService::explore: 13963fc86cba
  csrt::data::LichessExplorerService::handleOpeningReply: 3c48dcc04e41
  csrt::data::LichessExplorerService::m_cache: 6b99159e65aa
  csrt::domain::FEN::aggregatedKey: 490c288b022e
  csrt::domain::PositionKey: 968c6fae9e58
  csrt::domain::PositionKey::PositionKey: 2fb069692eb8
  csrt::domain::PositionKey::operator==: 525c1670a6c2
  csrt::domain::PositionMoves: bdc6d29ade45
  csrt::presentation::ExplorerViewModel: b11976c63ba3
  csrt::presentation::ExplorerViewModel::initConnections: 3be8a05ea2f9
  csrt::presentation::TableModel::moveClicked: 4c3fa3430f88
  csrt::presentation::TableModel::setPosition: dd1554f1beea
  csrt::root::CompositionRoot: bab16d4b69f3
  csrt::test::FakeOpeningExplorer: 16fc53de78b2
  csrt::test::TestExplorePosition: c3e1e00bd3d4
  csrt::test::TestExplorePosition::dropsFailureOfEarlierRequest: cc07fce98712
  csrt::test::TestExplorePosition::dropsReplyToEarlierRequest: f0b106e64acc
  csrt::test::TestExplorePosition::forwardsRequestToPort: c0a5358ee598
  csrt::test::TestExplorePosition::publishesFailureOfLatestRequest: 253bcef97d61
  csrt::test::TestExplorePosition::publishesReplyDeliveredDuringRequest: 2f93b1b95747
  csrt::test::TestExplorePosition::publishesReplyToLatestRequest: aaef32bf2cc0
  src/app/usecases/explore_position.cpp#match-explorer-replies: efa3d63dbffe
  src/data/explorer/lichess_explorer_service.cpp#reply-from-cache: 6abcefd4ef24
  src/presentation/viewmodels/explorer_viewmodel.cpp#request-position-statistics: b701fa37c321
  src/presentation/viewmodels/explorer_viewmodel.cpp#update-explorer-table: da8c5c812028
  tests/unit/app/test_explore_position.cpp#test-reply-during-request: 2f93b1b95747
---

# Opening Explorer

:::{depends} TableModel::moveClicked ExplorerViewModel::initConnections
The Opening Explorer shows which moves were played from the current board position in the Lichess database and how those games scored. Clicking a move in the table plays it on the board.
:::

## How statistics reach the table

:::{depends} src/presentation/viewmodels/explorer_viewmodel.cpp#request-position-statistics ExplorerViewModel::initConnections
When {cref}`Session` emits {cref}`Session::positionChanged`, {cref}`ExplorerViewModel` reads the current FEN and requests its statistics through {cref}`ExplorePosition`, the use case exposed to presentation.

```{literalinclude} ../../src/presentation/viewmodels/explorer_viewmodel.cpp
:language: cpp
:start-after: "[docs: request-position-statistics]"
:end-before: "[/docs: request-position-statistics]"
:dedent:
```
:::

:::{depends} src/presentation/viewmodels/explorer_viewmodel.cpp#request-position-statistics src/app/usecases/explore_position.cpp#match-explorer-replies OpeningExplorer LichessExplorerService::explore LichessExplorerService::handleOpeningReply src/presentation/viewmodels/explorer_viewmodel.cpp#update-explorer-table
Follow the numbered arrows for a successful lookup. Solid arrows are calls and dashed arrows are notifications. Steps 3 and 4 cross the App–Data boundary through the same {cref}`OpeningExplorer` port.

```{image} opening-explorer/opening-explorer-request-flow.svg
:alt: The app session notifies the presentation view model, which requests stats from the app use case. The lookup and result cross the OpeningExplorer port between App and Data. The use case forwards the matching result, and the view model updates the table.
:class: only-light
```

```{image} opening-explorer/opening-explorer-request-flow-dark.svg
:alt: The app session notifies the presentation view model, which requests stats from the app use case. The lookup and result cross the OpeningExplorer port between App and Data. The use case forwards the matching result, and the view model updates the table.
:class: only-dark
```
:::

:::{depends} src/app/usecases/explore_position.cpp#match-explorer-replies
{cref}`ExplorePosition` records the FEN before calling {cref}`OpeningExplorer::explore(fen)` so it can handle a reply during the call. It forwards a result or error only if the reply matches the most recently requested FEN.

```{literalinclude} ../../src/app/usecases/explore_position.cpp
:language: cpp
:start-after: "[docs: match-explorer-replies]"
:end-before: "[/docs: match-explorer-replies]"
:dedent:
```
:::

:::{depends} src/app/usecases/explore_position.cpp#match-explorer-replies src/presentation/viewmodels/explorer_viewmodel.cpp#update-explorer-table ExplorerViewModel::initConnections
On success, {cref}`ExplorePosition` forwards {cref}`ExplorePosition::explored(position)` to the view model, which fills the table through {cref}`TableModel::setPosition`.

```{literalinclude} ../../src/presentation/viewmodels/explorer_viewmodel.cpp
:language: cpp
:start-after: "[docs: update-explorer-table]"
:end-before: "[/docs: update-explorer-table]"
:dedent:
```
:::

:::{depends} OpeningExplorer CompositionRoot LichessExplorerService LichessExplorerService::explore LichessExplorerService::handleOpeningReply
{cref}`OpeningExplorer` is the driven port owned by the app layer. The composition root supplies {cref}`LichessExplorerService` as its runtime implementation. The adapter serves a cached result or fetches and parses the statistics from Lichess. See {cref}`src/main/composition_root.cpp` and {cref}`src/app/ports/opening_explorer.h`.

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
:::

## What the cache stores

:::{depends} PositionMoves LichessExplorerService::handleOpeningReply LichessExplorerService::m_cache
A lookup asks for one position. Its {cref}`PositionMoves` result holds the position's FEN, its game statistics, and a list of immediate moves with their own statistics. The Lichess adapter stores each fetched result under that position's {cref}`PositionKey`. Playing a listed move leads to a new position with its own cache lookup. See {cref}`src/domain/types/position/position_moves.h`.
:::

:::{depends} PositionKey::operator== PositionKey::PositionKey FEN::aggregatedKey src/data/explorer/lichess_explorer_service.cpp#reply-from-cache src/app/usecases/explore_position.cpp#match-explorer-replies
The cache key ignores the halfmove and fullmove counters so equivalent positions can share a result. On a hit, the adapter fills in the exact FEN from the new request and emits {cref}`OpeningExplorer::explored` before {cref}`LichessExplorerService::explore()` returns. Using the exact FEN lets {cref}`ExplorePosition` match the reply to the current request. See {cref}`src/data/explorer/lichess_explorer_service.cpp` and {cref}`src/domain/types/position/position_key.h`.

```{literalinclude} ../../src/data/explorer/lichess_explorer_service.cpp
:language: cpp
:start-after: "[docs: reply-from-cache]"
:end-before: "[/docs: reply-from-cache]"
:dedent:
```
:::

## What the tests verify

:::{depends} TestExplorePosition FakeOpeningExplorer
{cref}`tests/unit/app/test_explore_position.cpp` runs {cref}`ExplorePosition` with an in-memory {cref}`FakeOpeningExplorer`. The fake records requests and lets each test deliver replies and errors at controlled times.
:::

| Functionality tested | Test case |
| --- | --- |
| Forward the exact requested FEN to the port once. | {cref}`forwardsRequestToPort` |
| On success, publish the current FEN and its position and move statistics once, with no error. | {cref}`publishesReplyToLatestRequest` |
| Ignore a successful reply for an earlier FEN and publish the reply for the current FEN. | {cref}`dropsReplyToEarlierRequest` |
| Publish the error message for the current FEN once, with no result. | {cref}`publishesFailureOfLatestRequest` |
| Ignore an error for an earlier FEN. | {cref}`dropsFailureOfEarlierRequest` |
| Publish a matching reply that the port emits before {cref}`OpeningExplorer::explore` returns. | {cref}`publishesReplyDeliveredDuringRequest` |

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
