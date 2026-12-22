---
type: feature-design
status: built
code-refs:
  csrt::application::ExplorePosition: 5f403a4bf940
  csrt::application::ExplorePosition::ExplorePosition: 1bf9c7e8d312
  csrt::application::ExplorePosition::currentPosition: 77695afb9a51
  csrt::application::ExplorePosition::currentResult: 876a9c7cbfed
  csrt::application::ExplorePosition::explore: 4e97174d484b
  csrt::application::ExplorePosition::explored: 3091c6140e5e
  csrt::application::ExplorePosition::failed: 6b173b2f4cb8
  csrt::application::ExplorePosition::playMove: bfbf083b16e8
  csrt::application::OpeningExplorer: a92b115c459a
  csrt::application::Session::playMove: 6e130ec55ee5
  csrt::application::Session::positionChanged: 678d942fbde4
  csrt::data::LichessExplorerService: ea57f0686153
  csrt::data::LichessExplorerService::explore: 7dc918e8a27e
  csrt::data::LichessExplorerService::handleOpeningReply: ee6beb70f4d0
  csrt::data::LichessRequestBuilder::buildApiUrl: 44a50ffce52a
  csrt::domain::Board::playMove: dc541a6fc25c
  csrt::domain::PositionStats: a8e107ad81b7
  csrt::domain::san: '282060088266'
  csrt::presentation::ExplorerTableModel: 569360cad667
  csrt::presentation::ExplorerTableModel::data: 705d08ce68e6
  csrt::presentation::ExplorerTableModel::handleClick: f845d8bffd56
  csrt::presentation::ExplorerTableModel::headerData: 914466d54454
  csrt::presentation::ExplorerTableModel::moveClicked: e6c290c508f3
  csrt::presentation::ExplorerTableModel::rowCount: d9c77da71e24
  csrt::presentation::ExplorerTableModel::setPosition: c85ba1cc5f8f
  csrt::presentation::ExplorerViewModel: d57f7d6bcc4b
  csrt::presentation::ExplorerViewModel::ExplorerViewModel: dd13353aef61
  csrt::presentation::ExplorerViewModel::indexClicked: 74835a6f3877
  csrt::presentation::ExplorerViewModel::initConnections: 11421638fb74
  csrt::presentation::ExplorerViewModel::m_positionSummary: 36e0e6aee77c
  csrt::presentation::ExplorerViewModel::positionSummaryChanged: eaf6d8863533
  csrt::presentation::ExplorerViewModel::tableModel: 1c337ff579b0
  csrt::presentation::ExplorerViewModel::updatePositionSummary: 777a0f647032
  csrt::root::CompositionRoot: 898348015c13
  csrt::root::CompositionRoot::CompositionRoot: 69f6ff39b953
  csrt::test::FakeOpeningExplorer: 7dc8b7baa174
  csrt::test::TestExplorePosition: 689c3ab121d0
  csrt::test::TestExplorePosition::returningToStoredPositionPublishesWithoutRequest: f5c6c2b15306
  csrt::test::TestExplorerComponent: 2c7615cf4a20
  csrt::test::TestExplorerViewModel: a955980c90d1
  csrt::ui::ExplorerComponent: b0715d0eea3a
  csrt::ui::ExplorerComponent::ExplorerComponent: 782c0456a1c8
  csrt::ui::ExplorerComponent::initConnections: f1be79944a3b
  csrt::ui::ExplorerComponent::initLayout: 75557a554247
  csrt::ui::ExplorerComponent::updateSummaryLabel: fa315d026d88
  csrt::ui::ExplorerTableView: 4f91acabc23c
  csrt::ui::ExplorerTableView::ExplorerTableView: 7430f9773802
  csrt::ui::StatsPainter::paint: 04bc649c3438
  csrt::ui::WinrateDelegate::paint: e0c9779bf6a7
  src/app/usecases/explore_position.cpp#match-explorer-replies: 04d5960b0508
  src/app/usecases/explore_position.cpp#request-position-statistics: 3cbafbb0d0ae
  src/presentation/explorer/explorer_vm.cpp#update-explorer-table: df1c444651df
---

# Opening Explorer

:::{depends} ExplorePosition::ExplorePosition ExplorePosition::playMove ExplorerTableModel::data src/presentation/explorer/explorer_vm.cpp#update-explorer-table
Players studying an opening can see which moves Lichess games played from the current
[chessboard position](chessboard.md) and how those games ended. The table follows play on
the board, including moves chosen from the explorer.
:::

## Goals and non-goals

:::{depends} ExplorePosition::playMove src/app/usecases/explore_position.cpp#request-position-statistics ExplorerTableModel::data ExplorerViewModel::updatePositionSummary
The explorer supports comparing candidate moves by their popularity and results while playing
through an opening. Its scope is the current position and the moves played directly from it.
Recording lines and keeping statistics with a repertoire belong to the
[Repertoire editor](repertoire-editor.md).
:::

## Using the explorer

:::{depends} ExplorePosition::ExplorePosition ExplorerTableModel::headerData ExplorerTableModel::rowCount ExplorerViewModel::m_positionSummary ExplorerViewModel::updatePositionSummary WinrateDelegate::paint StatsPainter::paint
The first lookup starts when the app opens. Each row shows the **Move**, its **Popularity**
among games from that position, and a **Win Rates** bar. The bar shows **No games** if the
move has no recorded games. The summary below the table shows total games, White wins, draws and
Black wins for the position. It starts with a placeholder until the first result.
:::

:::{depends} src/app/usecases/explore_position.cpp#request-position-statistics src/presentation/explorer/explorer_vm.cpp#update-explorer-table
Click a row to try the move. The table and summary keep the latest result they displayed while
another position loads. Returning to a position with a stored result, for example with **Undo**,
shows that result immediately through the [explorer session's lookup](../components/explorer-session.md#answer-or-ask).
:::

## Components and state

:::{depends} ExplorePosition ExplorerTableModel::setPosition ExplorerViewModel::updatePositionSummary
{cref}`ExplorePosition` connects the shared board position and explorer statistics to the view
model. The table and summary keep display copies of the data they receive.

| State | Owner |
| --- | --- |
| Current board position | [Session](../components/session.md#state-and-invariants) |
| Stored results and pending lookup keys | [ExplorerSession](../components/explorer-session.md#state-and-invariants) |
| Position key, counts and move rows used by the table | {cref}`ExplorerTableModel` |
| Formatted position summary | {cref}`ExplorerViewModel` |
:::

:::{depends} src/app/usecases/explore_position.cpp#request-position-statistics src/app/usecases/explore_position.cpp#match-explorer-replies LichessExplorerService::explore LichessExplorerService::handleOpeningReply src/presentation/explorer/explorer_vm.cpp#update-explorer-table
The diagram follows a successful lookup for a new position. Solid arrows show calls and
dashed arrows show notifications.

- **Steps 1–2.** The board session announces the change. {cref}`ExplorePosition` asks the
  explorer session for statistics.
- **Steps 3–4.** The explorer session sends the request to the Lichess adapter through the
  {cref}`OpeningExplorer` port. The reply comes back through the same port.
- **Steps 5–7.** The explorer session announces the result. If the position still matches the
  board, the use case publishes the result and the view model updates the move table.

```{diagram}
:alt: A board change triggers a Lichess lookup. The view model updates the move table only if the reply matches the current position.
:numbered:
:wrap-px: 103

layer "App" across @app {
    explore = component "ExplorePosition" "Follows the position and passes on its results." "Use case"
    group "Sessions" down {
        session = component "Session" "Tracks the board position." "Session state"
        results = component "ExplorerSession" "Stores every result and tracks pending requests." "Explorer results owner"
    }
    port = port "OpeningExplorer" "App-owned port"
}
layer "Presentation" @presentation {
    vm = component "ExplorerViewModel" "Shows the published stats." "View model"
    table = component "ExplorerTableModel" "Provides rows for the move table." "Qt item model"
}
layer "Data" @data {
    adapter = component "LichessExplorerService" "Implements OpeningExplorer by fetching from Lichess." "Data adapter"
}
vm under explore
adapter under port

session -> explore "Announces position change" notification
explore -> results "explore(position)"
results -> adapter "explore(position)" via port
adapter -> results "explored(position)" notification via port
results -> explore "resultReady(position)" notification
explore -> vm "Publishes current result" notification
vm -> table "Updates move table"
```

:::

## Flows

### How statistics reach the table

:::{depends} ExplorePosition::ExplorePosition ExplorePosition::currentPosition src/app/usecases/explore_position.cpp#request-position-statistics src/app/usecases/explore_position.cpp#match-explorer-replies src/presentation/explorer/explorer_vm.cpp#update-explorer-table ExplorerViewModel::initConnections ExplorerComponent::initConnections
1. On construction and on each {cref}`Session::positionChanged`, {cref}`ExplorePosition` derives
   a key from the board and asks the [explorer session](../components/explorer-session.md#answer-or-ask)
   for that position's result. An explicit call to {cref}`ExplorePosition::explore` requests a
   refresh of the current position.
2. When a result arrives, the use case compares its
   [position key](../components/explorer-session.md#state-and-invariants) with the board's key at
   that moment. It emits {cref}`ExplorePosition::explored` for a match. A result for a position
   the player has left is available through the explorer session on returning to it.
3. The view model replaces the table rows and updates the summary from the same result.
   {cref}`ExplorerComponent` updates the label when
   {cref}`ExplorerViewModel::positionSummaryChanged` fires.
:::

### How a click becomes a move

:::{depends} ExplorerComponent::initConnections ExplorerViewModel::indexClicked ExplorerTableModel::handleClick ExplorerViewModel::initConnections ExplorePosition::playMove Session::playMove
1. The component sends the clicked index to {cref}`ExplorerViewModel::indexClicked`. The view
   model passes it to {cref}`ExplorerTableModel::handleClick`, which emits
   {cref}`ExplorerTableModel::moveClicked` with the row's UCI move for a valid row.
2. The view model calls {cref}`ExplorePosition::playMove`, which asks the session to play the
   move. A successful move [announces the new position](../components/session.md#position-change-notifications)
   and triggers the next lookup.
:::

## Details

### How the table is built

:::{depends} ExplorerComponent::ExplorerComponent ExplorerComponent::initLayout ExplorerViewModel::tableModel ExplorerTableView::ExplorerTableView
{cref}`ExplorerComponent` installs the view model's table model on {cref}`ExplorerTableView`
and places the summary label below it. The table is read-only and selects one row at a time.
Move and Popularity fit their contents, and the Win Rates column takes the remaining width.
The view applies these settings across model resets and window resizes.
:::

:::{depends} ExplorerTableModel::setPosition ExplorerTableModel::data domain::san WinrateDelegate::paint StatsPainter::paint
{cref}`ExplorerTableModel::setPosition` replaces the rows with one model reset.

| Column | Data from the model |
| --- | --- |
| Move | Standard algebraic notation (SAN) in the explored position, with UCI text as a fallback if the move is illegal there. Both `Qt::DisplayRole` and `Qt::EditRole` return this text. |
| Popularity | The move's share of the position's games as a percentage under `Qt::DisplayRole` and `Qt::EditRole`. |
| Win Rates | The move's {cref}`PositionStats` under `Qt::UserRole`. {cref}`WinrateDelegate::paint` uses {cref}`StatsPainter::paint` to draw white, grey and black segments for White wins, draws and Black wins. |
:::

### How Lichess is queried

:::{depends} CompositionRoot CompositionRoot::CompositionRoot LichessExplorerService::explore LichessExplorerService::handleOpeningReply LichessRequestBuilder::buildApiUrl
The composition root supplies {cref}`LichessExplorerService` to the explorer session as the
implementation of {cref}`OpeningExplorer`. The adapter sends the position key in the **fen**
query parameter and parses successful responses into position and move statistics. Each call
makes a new request to Lichess.
:::

## Failure behaviour

:::{depends} LichessExplorerService::explore LichessExplorerService::handleOpeningReply src/app/usecases/explore_position.cpp#match-explorer-replies ExplorePosition::failed ExplorerViewModel::initConnections ExplorerComponent::initConnections src/presentation/explorer/explorer_vm.cpp#update-explorer-table
The adapter aborts a stalled transfer after 30 seconds without data, using Qt's default transfer
timeout. It logs network errors and reports them through the port. The use case emits
{cref}`ExplorePosition::failed` only when the failure matches the current board position.
Nothing in presentation or the UI subscribes to that signal. The player sees the last successful
table and summary, or the empty table and placeholder if there has been no success.
:::

:::{depends} ExplorerTableModel::handleClick Session::playMove domain::Board::playMove
A click outside the rows plays nothing. A move from a table still showing an earlier position
must be legal on the current board. An illegal move leaves the board and lookup unchanged.
:::

## Design decisions

:::{depends} ExplorePosition::ExplorePosition ExplorePosition::currentResult src/app/usecases/explore_position.cpp#match-explorer-replies ExplorerViewModel::ExplorerViewModel ExplorerComponent::ExplorerComponent ExplorerComponent::updateSummaryLabel
- Publish stored and fetched results through the same use-case signal so the view model has one
  update path.
- Match each reply against the board position at the time the reply arrives.
- Read {cref}`ExplorePosition::currentResult` when constructing the view model. The first request
  starts in the use-case constructor, and a reply may already have arrived by the time the view
  model subscribes. The component reads the resulting summary when it creates the label.
:::

## Tests

:::{depends} TestExplorePosition TestExplorePosition::returningToStoredPositionPublishesWithoutRequest TestExplorerViewModel TestExplorerComponent FakeOpeningExplorer
The use-case tests drive a real board session by playing and undoing moves. They run a real
explorer session over {cref}`FakeOpeningExplorer`, which lets the tests control when replies
arrive. The view-model and offscreen widget suites use the same fake port.
:::

- {ref}`TestExplorePosition <test-index-testexploreposition>`
- {ref}`TestExplorerViewModel <test-index-testexplorerviewmodel>`
- {ref}`TestExplorerTableModel <test-index-testexplorertablemodel>`
- {ref}`TestExplorerComponent <test-index-testexplorercomponent>`

## Design changes

**2026-12-09.** Explorer results moved from the Lichess adapter into the app layer so the
repertoire editor could reuse results throughout the application's lifetime. Discarding the
results when opening a repertoire served no requirement. The adapter became a fetcher and a
refresh still calls the existing port (b5e198d, 8c81428).

## Related

- The explorer session owns shared results under
  [ADR-0003](../../adr/0003-one-source-of-truth-for-every-piece-of-shared-state.md).
- The view model goes through the use case under
  [ADR-0005](../../adr/0005-reach-the-app-layer-only-through-use-cases.md).
- The port and use case publish through Qt Core signals under
  [ADR-0006](../../adr/0006-allow-qt-core-in-the-app-layer.md).
- The [Layering design](../../architecture/layering-design.md) describes the boundaries these
  calls cross.
- The [ExplorePosition API](../../api/app/explore-position.md) lists the operations and signals
  available to presentation.
