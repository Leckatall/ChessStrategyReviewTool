---
code-refs:
  csrt::application::ExplorePosition: d456ef19836d
  csrt::application::ExplorePosition::explored: 3091c6140e5e
  csrt::application::OpeningExplorer: 178733c89a6d
  csrt::application::OpeningExplorer::explore: 4e2a874908ea
  csrt::application::OpeningExplorer::explored: 365aff18964d
  csrt::application::Session: 2973217b46b2
  csrt::application::Session::playMove: 6e130ec55ee5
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
  csrt::domain::PositionStats: a8e107ad81b7
  csrt::presentation::ExplorerTableModel: 0dd907fa53c3
  csrt::presentation::ExplorerTableModel::data: d67402c7c6e7
  csrt::presentation::ExplorerTableModel::handleClick: f845d8bffd56
  csrt::presentation::ExplorerTableModel::headerData: 914466d54454
  csrt::presentation::ExplorerTableModel::moveClicked: e6c290c508f3
  csrt::presentation::ExplorerTableModel::setPosition: 0b1b1fee7412
  csrt::presentation::ExplorerViewModel: afc0c19de8d0
  csrt::presentation::ExplorerViewModel::ExplorerViewModel: 43f19036b0ea
  csrt::presentation::ExplorerViewModel::indexClicked: 74835a6f3877
  csrt::presentation::ExplorerViewModel::initConnections: d05110ddfbde
  csrt::presentation::ExplorerViewModel::m_positionSummary: 36e0e6aee77c
  csrt::presentation::ExplorerViewModel::positionSummary: ab4a0fc12027
  csrt::presentation::ExplorerViewModel::positionSummaryChanged: eaf6d8863533
  csrt::presentation::ExplorerViewModel::tableModel: 1c337ff579b0
  csrt::presentation::ExplorerViewModel::updatePositionSummary: 777a0f647032
  csrt::root::CompositionRoot: 46c7000d5b7b
  csrt::test::FakeOpeningExplorer: 16fc53de78b2
  csrt::test::TestExplorePosition: c3e1e00bd3d4
  csrt::test::TestExplorePosition::dropsFailureOfEarlierRequest: cc07fce98712
  csrt::test::TestExplorePosition::dropsReplyToEarlierRequest: f0b106e64acc
  csrt::test::TestExplorePosition::forwardsRequestToPort: c0a5358ee598
  csrt::test::TestExplorePosition::publishesFailureOfLatestRequest: 253bcef97d61
  csrt::test::TestExplorePosition::publishesReplyDeliveredDuringRequest: 2f93b1b95747
  csrt::test::TestExplorePosition::publishesReplyToLatestRequest: aaef32bf2cc0
  csrt::test::TestExplorerComponent: 2c7615cf4a20
  csrt::test::TestExplorerComponent::clickOnRowPlaysMove: bf3531bd47f8
  csrt::test::TestExplorerComponent::columnsNotResizableByDragging: 4145669864d5
  csrt::test::TestExplorerComponent::startingPositionShownWithoutAMove: c341a3271221
  csrt::test::TestExplorerComponent::summaryLabelShowsExploredPosition: e8aa76ed4852
  csrt::test::TestExplorerComponent::winRatesColumnFillsWidth: fff6a1127493
  csrt::test::TestExplorerTableModel: caef41b00b38
  csrt::test::TestExplorerTableModel::columnsAndHeaders: 6e3773f8edfd
  csrt::test::TestExplorerTableModel::emptyBeforeAnyPosition: a8c91da8aaa1
  csrt::test::TestExplorerTableModel::handleClickEmitsMoveForRow: f6a3bd937240
  csrt::test::TestExplorerTableModel::handleClickOutsideRowsEmitsNothing: 728de53a1833
  csrt::test::TestExplorerTableModel::rowsFollowPosition: 14f464ed6d7b
  csrt::test::TestExplorerTableModel::setPositionResetsOnce: 3240953e11f8
  csrt::test::TestExplorerTableModel::winRatesUnderUserRole: 0e51746149d4
  csrt::test::TestExplorerViewModel: b55d720b1a77
  csrt::test::TestExplorerViewModel::clickOutsideRowsPlaysNothing: 74af4e99ee4b
  csrt::test::TestExplorerViewModel::exploredPositionUpdatesSummary: edfcc4032a8a
  csrt::test::TestExplorerViewModel::indexClickedPlaysMove: bbe975ecd726
  csrt::test::TestExplorerViewModel::positionChangeRequestsStatistics: 9672cd84d40f
  csrt::test::TestExplorerViewModel::samePositionNotRequestedTwice: 7bb8b1eada15
  csrt::test::TestExplorerViewModel::startingPositionRequestedOnConstruction: 4b95b805dffc
  csrt::ui::ExplorerComponent: b0715d0eea3a
  csrt::ui::ExplorerComponent::ExplorerComponent: 782c0456a1c8
  csrt::ui::ExplorerComponent::initConnections: f1be79944a3b
  csrt::ui::ExplorerComponent::initLayout: 75557a554247
  csrt::ui::ExplorerComponent::updateSummaryLabel: fa315d026d88
  csrt::ui::ExplorerTableView: 4f91acabc23c
  csrt::ui::ExplorerTableView::ExplorerTableView: 7430f9773802
  csrt::ui::MoveCard::MoveCard: 3bf1c9f4654b
  csrt::ui::StatsPainter::paint: 04bc649c3438
  csrt::ui::StatsWidget: d3c51d3aaa0f
  csrt::ui::StatsWidget::paintEvent: 333465b7d5c2
  csrt::ui::WinrateDelegate: 56263ba153ef
  csrt::ui::WinrateDelegate::paint: e0c9779bf6a7
  src/app/usecases/explore_position.cpp#match-explorer-replies: efa3d63dbffe
  src/data/explorer/lichess_explorer_service.cpp#reply-from-cache: 6abcefd4ef24
  src/presentation/viewmodels/explorer_viewmodel.cpp#request-position-statistics: b701fa37c321
  src/presentation/viewmodels/explorer_viewmodel.cpp#update-explorer-table: 93ba61b2989b
  tests/unit/app/test_explore_position.cpp#test-reply-during-request: 2f93b1b95747
---

# Opening Explorer

The Opening Explorer shows which moves were played from the current board position in the Lichess database and how those games scored.

## Using the explorer

:::{depends} ExplorerViewModel::ExplorerViewModel ExplorerViewModel::m_positionSummary ExplorerComponent::ExplorerComponent ExplorerComponent::initConnections ExplorerTableModel::headerData ExplorerTableModel::data ExplorerTableModel::setPosition ExplorerTableModel::handleClick ExplorerViewModel::initConnections ExplorerViewModel::updatePositionSummary WinrateDelegate::paint StatsPainter::paint src/presentation/viewmodels/explorer_viewmodel.cpp#update-explorer-table
The explorer loads the starting position when the app opens. Each row shows a **Move**, its **Popularity** among games from that position, and a **Win Rates** bar showing how those games ended. The bar reads **No games** when there are no recorded games for the move.

Click a move's row to play it on the board and look up the resulting position. The label below the table shows the total games, White wins, draws and Black wins for the whole position. It starts with a placeholder until the first result arrives. The table and label show the latest successful result while the next request is in progress.
:::

## How a click becomes a move

:::{depends} ExplorerComponent::initConnections ExplorerTableModel::handleClick ExplorerViewModel::initConnections Session::playMove src/presentation/viewmodels/explorer_viewmodel.cpp#request-position-statistics
{cref}`ExplorerComponent` connects the table view's click signal directly to {cref}`ExplorerViewModel::indexClicked`. The view model passes the index to {cref}`ExplorerTableModel::handleClick`. For a valid row, the model emits {cref}`ExplorerTableModel::moveClicked` with the row's UCI move, and the view model calls {cref}`Session::playMove`. An invalid index produces no move.

After a successful move, {cref}`Session::positionChanged` tells the views that the [shared board position](chessboard.md#how-the-position-is-shared) has changed and triggers the next explorer lookup. The view model's direct call to the session is listed under [remaining architecture debt](../architecture/layering-design.md#todays-code-compared-with-this-design).
:::

## How the table is built

:::{depends} ExplorerComponent::ExplorerComponent ExplorerComponent::initLayout ExplorerViewModel::tableModel ExplorerTableView::ExplorerTableView
{cref}`ExplorerComponent` hosts the {cref}`ExplorerTableView` and the summary label below it. The view model owns the {cref}`ExplorerTableModel` and the component installs it on the view. The table is read-only and selects one row at a time. The view installs the {cref}`WinrateDelegate` for the last column. Move and Popularity fit their contents, and Win Rates takes the remaining width. The view sets the widths across model resets and window resizes.
:::

:::{depends} ExplorerTableModel::headerData ExplorerTableModel::data ExplorerTableModel::setPosition WinrateDelegate::paint
{cref}`ExplorerTableModel::setPosition` replaces all the rows with one model reset. Each row represents a move from the explored position.

| Column | Data from the model |
| --- | --- |
| Move | The move in standard algebraic notation (SAN) for the explored FEN, under `Qt::DisplayRole` and `Qt::EditRole`. |
| Popularity | The percentage of the position's games that were played with this move, under `Qt::DisplayRole` and `Qt::EditRole`. |
| Win Rates | The move's {cref}`PositionStats` under `Qt::UserRole`, which the delegate reads to draw the bar. |
:::

:::{depends} WinrateDelegate::paint StatsPainter::paint StatsWidget::paintEvent MoveCard::MoveCard
{cref}`WinrateDelegate::paint` calls {cref}`StatsPainter::paint` to draw opaque white, grey and black segments for White wins, draws and Black wins. Repertoire move cards use the same painter through {cref}`StatsWidget`.
:::

## How statistics reach the table

:::{depends} src/presentation/viewmodels/explorer_viewmodel.cpp#request-position-statistics ExplorerViewModel::ExplorerViewModel ExplorerViewModel::initConnections
When {cref}`Session` emits {cref}`Session::positionChanged`, {cref}`ExplorerViewModel` reads the current FEN and requests its statistics through {cref}`ExplorePosition`, the use case exposed to presentation. It skips the request if that FEN matches the last one it recorded. The session announces no change for the position it starts in, so the view model requests that position's statistics when it is constructed.

```{literalinclude} ../../src/presentation/viewmodels/explorer_viewmodel.cpp
:language: cpp
:start-after: "[docs: request-position-statistics]"
:end-before: "[/docs: request-position-statistics]"
:dedent:
```
:::

:::{depends} src/presentation/viewmodels/explorer_viewmodel.cpp#request-position-statistics src/app/usecases/explore_position.cpp#match-explorer-replies OpeningExplorer LichessExplorerService::explore LichessExplorerService::handleOpeningReply src/presentation/viewmodels/explorer_viewmodel.cpp#update-explorer-table ExplorerTableModel::setPosition
Follow the numbered arrows for a successful lookup after a position change. Solid arrows are calls and dashed arrows are notifications. Steps 3 and 4 cross the App–Data boundary through the same {cref}`OpeningExplorer` port.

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

:::{depends} src/app/usecases/explore_position.cpp#match-explorer-replies src/presentation/viewmodels/explorer_viewmodel.cpp#update-explorer-table ExplorerViewModel::initConnections ExplorerViewModel::updatePositionSummary ExplorerComponent::ExplorerComponent ExplorerComponent::initConnections ExplorerComponent::updateSummaryLabel
On success, {cref}`ExplorePosition` forwards {cref}`ExplorePosition::explored(position)` to the view model. It fills the table through {cref}`ExplorerTableModel::setPosition` and formats the position's total games and result counts from the same reply. The component reads {cref}`ExplorerViewModel::positionSummary` on construction and again whenever {cref}`ExplorerViewModel::positionSummaryChanged` fires.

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

:::{depends} TestExplorerTableModel TestExplorerViewModel TestExplorerComponent FakeOpeningExplorer
The presentation tests check the model and view model. The offscreen component tests deliver replies through the same fake explorer, then exercise the widget and inspect its label or header state.
:::

| Suite | Functionality tested | Test cases |
| --- | --- | --- |
| {cref}`TestExplorerTableModel` | Column order and headings, empty initial table, and SAN and popularity for each move. | {cref}`columnsAndHeaders`, {cref}`emptyBeforeAnyPosition`, {cref}`rowsFollowPosition` |
| {cref}`TestExplorerTableModel` | Win rates come from `Qt::UserRole`. Replacing a position emits one model reset. | {cref}`winRatesUnderUserRole`, {cref}`setPositionResetsOnce` |
| {cref}`TestExplorerTableModel` | A valid row click emits its move. An invalid index emits nothing. | {cref}`handleClickEmitsMoveForRow`, {cref}`handleClickOutsideRowsEmitsNothing` |
| {cref}`TestExplorerViewModel` | Construction requests the starting position. A position change requests its FEN and a repeated notification for that FEN is skipped. | {cref}`startingPositionRequestedOnConstruction`, {cref}`positionChangeRequestsStatistics`, {cref}`samePositionNotRequestedTwice` |
| {cref}`TestExplorerViewModel` | A matching reply updates the summary. A valid index plays the move and an invalid index leaves the board as it was. | {cref}`exploredPositionUpdatesSummary`, {cref}`indexClickedPlaysMove`, {cref}`clickOutsideRowsPlaysNothing` |
| {cref}`TestExplorerComponent` | Clicking a row plays its move. A reply updates the summary label, including when it arrives before the first move. | {cref}`clickOnRowPlaysMove`, {cref}`summaryLabelShowsExploredPosition`, {cref}`startingPositionShownWithoutAMove` |
| {cref}`TestExplorerComponent` | The header fills the viewport before and after resizing, with Win Rates taking the remaining width. Column widths cannot be dragged. | {cref}`winRatesColumnFillsWidth`, {cref}`columnsNotResizableByDragging` |

From the repository root, build and run the focused suites.

```powershell
cmake --build --preset debug --target test_explore_position test_explorer_table_model test_explorer_viewmodel test_explorer_component
ctest --preset debug -R '^(test_explore_position|test_explorer_(table_model|viewmodel|component))$'
```
