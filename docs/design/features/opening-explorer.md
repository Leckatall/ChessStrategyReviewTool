---
type: feature-design
status: built
code-refs:
  csrt::application::ExplorePosition: 5f403a4bf940
  csrt::application::ExplorePosition::ExplorePosition: 1bf9c7e8d312
  csrt::application::ExplorePosition::currentResult: 876a9c7cbfed
  csrt::application::ExplorePosition::explore: 4e97174d484b
  csrt::application::ExplorePosition::explored: 3091c6140e5e
  csrt::application::ExplorePosition::failed: 6b173b2f4cb8
  csrt::application::ExplorePosition::playMove: bfbf083b16e8
  csrt::application::ExplorerSession: 7540e5819024
  csrt::application::ExplorerSession::ExplorerSession: dba69532dcaa
  csrt::application::ExplorerSession::explore: 4726a04cb6b8
  csrt::application::ExplorerSession::failed: ed3359d86405
  csrt::application::ExplorerSession::isPending: 9de1187ad3be
  csrt::application::ExplorerSession::refresh: 9c374919d9a4
  csrt::application::ExplorerSession::result: 256e6fb3037d
  csrt::application::ExplorerSession::resultReady: 389c50fba6e2
  csrt::application::OpeningExplorer: a92b115c459a
  csrt::application::OpeningExplorer::explore: fa1b960b053c
  csrt::application::OpeningExplorer::explored: 365aff18964d
  csrt::application::Session: 2973217b46b2
  csrt::application::Session::playMove: 6e130ec55ee5
  csrt::application::Session::positionChanged: 678d942fbde4
  csrt::data::LichessExplorerService: ea57f0686153
  csrt::data::LichessExplorerService::explore: 7dc918e8a27e
  csrt::data::LichessExplorerService::handleOpeningReply: ee6beb70f4d0
  csrt::data::LichessRequestBuilder::buildApiUrl: 44a50ffce52a
  csrt::domain::Board::playMove: dc541a6fc25c
  csrt::domain::PositionKey: 63b7677b306e
  csrt::domain::PositionKey::PositionKey: 98b8f882417f
  csrt::domain::PositionKey::operator==: e0125927cad9
  csrt::domain::PositionMoves: f3ecbab08ee1
  csrt::domain::PositionStats: a8e107ad81b7
  csrt::domain::san: '282060088266'
  csrt::presentation::ExplorerTableModel: 569360cad667
  csrt::presentation::ExplorerTableModel::data: 705d08ce68e6
  csrt::presentation::ExplorerTableModel::handleClick: f845d8bffd56
  csrt::presentation::ExplorerTableModel::headerData: 914466d54454
  csrt::presentation::ExplorerTableModel::moveClicked: e6c290c508f3
  csrt::presentation::ExplorerTableModel::setPosition: c85ba1cc5f8f
  csrt::presentation::ExplorerViewModel: d57f7d6bcc4b
  csrt::presentation::ExplorerViewModel::ExplorerViewModel: dd13353aef61
  csrt::presentation::ExplorerViewModel::indexClicked: 74835a6f3877
  csrt::presentation::ExplorerViewModel::initConnections: 11421638fb74
  csrt::presentation::ExplorerViewModel::m_positionSummary: 36e0e6aee77c
  csrt::presentation::ExplorerViewModel::positionSummary: ab4a0fc12027
  csrt::presentation::ExplorerViewModel::positionSummaryChanged: eaf6d8863533
  csrt::presentation::ExplorerViewModel::tableModel: 1c337ff579b0
  csrt::presentation::ExplorerViewModel::updatePositionSummary: 777a0f647032
  csrt::root::CompositionRoot: c141189bae22
  csrt::root::CompositionRoot::CompositionRoot: 28bcb14aa2cb
  csrt::test::FakeOpeningExplorer: 7dc8b7baa174
  csrt::test::TestExplorePosition: 689c3ab121d0
  csrt::test::TestExplorerComponent: 2c7615cf4a20
  csrt::test::TestExplorerSession: d90014780222
  csrt::test::TestExplorerTableModel: e0e80594baa5
  csrt::test::TestExplorerViewModel: a955980c90d1
  csrt::ui::ExplorerComponent: b0715d0eea3a
  csrt::ui::ExplorerComponent::ExplorerComponent: 782c0456a1c8
  csrt::ui::ExplorerComponent::initConnections: f1be79944a3b
  csrt::ui::ExplorerComponent::initLayout: 75557a554247
  csrt::ui::ExplorerComponent::updateSummaryLabel: fa315d026d88
  csrt::ui::ExplorerTableView: 4f91acabc23c
  csrt::ui::ExplorerTableView::ExplorerTableView: 7430f9773802
  csrt::ui::StatsPainter::paint: 04bc649c3438
  csrt::ui::WinrateDelegate: 56263ba153ef
  csrt::ui::WinrateDelegate::paint: e0c9779bf6a7
  src/app/session/explorer_session.cpp#answer-or-ask: 0b61c4343549
  src/app/session/explorer_session.cpp#store-explorer-replies: 366774733d0d
  src/app/usecases/explore_position.cpp#match-explorer-replies: 04d5960b0508
  src/app/usecases/explore_position.cpp#request-position-statistics: 3cbafbb0d0ae
  src/presentation/explorer/explorer_vm.cpp#update-explorer-table: df1c444651df
  tests/app/test_explore_position.cpp#test-reply-during-request: 38548a675028
---

# Opening Explorer

The Opening Explorer shows which moves were played from the current board position in the Lichess database and how those games scored.

## Using the explorer

:::{depends} ExplorePosition::ExplorePosition ExplorePosition::playMove Board::playMove ExplorerViewModel::ExplorerViewModel ExplorerViewModel::m_positionSummary ExplorerComponent::ExplorerComponent ExplorerComponent::initConnections ExplorerTableModel::headerData ExplorerTableModel::data ExplorerTableModel::setPosition ExplorerTableModel::handleClick ExplorerViewModel::initConnections ExplorerViewModel::updatePositionSummary WinrateDelegate::paint StatsPainter::paint src/presentation/explorer/explorer_vm.cpp#update-explorer-table src/app/usecases/explore_position.cpp#request-position-statistics
The explorer loads the starting position when the app opens. Each row shows a **Move**, its **Popularity** among games from that position, and a **Win Rates** bar showing how those games ended. The bar reads **No games** when there are no recorded games for the move.

Click a move's row to play it on the board and look up the resulting position. The label below the table shows the total games, White wins, draws and Black wins for the whole position. It starts with a placeholder until the first result arrives. The table and label keep showing the latest successful result while the next request is in progress. A position already looked up while the app runs, such as one returned to with **Undo**, shows its result at once, without a new request. A listed move must still be legal on the current board to be played.
:::

## How a click becomes a move

:::{depends} ExplorerComponent::initConnections ExplorerTableModel::handleClick ExplorerViewModel::initConnections ExplorePosition::playMove Session::playMove Board::playMove src/app/usecases/explore_position.cpp#request-position-statistics
{cref}`ExplorerComponent` connects the table view's click signal directly to {cref}`ExplorerViewModel::indexClicked`. The view model passes the index to {cref}`ExplorerTableModel::handleClick`. For a valid row, the model emits {cref}`ExplorerTableModel::moveClicked` with the row's UCI move, and the view model calls {cref}`ExplorePosition::playMove`, which asks the session to play it. An invalid index produces no move.

{cref}`domain::Board::playMove` checks the move against the current position's legal moves. The same check applies to a move from an earlier result that is still visible in the table.

After a successful move, {cref}`Session::positionChanged` tells the use case that the [shared board position](chessboard.md#how-the-position-is-shared) has changed, which shows the new position's stored result or triggers its lookup.
:::

## How the table is built

:::{depends} ExplorerComponent::ExplorerComponent ExplorerComponent::initLayout ExplorerViewModel::tableModel ExplorerTableView::ExplorerTableView
{cref}`ExplorerComponent` hosts the {cref}`ExplorerTableView` and the summary label below it. The view model owns the {cref}`ExplorerTableModel` and the component installs it on the view. The table is read-only and selects one row at a time. The view installs the {cref}`WinrateDelegate` for the last column. Move and Popularity fit their contents, and Win Rates takes the remaining width. The view sets the widths across model resets and window resizes.
:::

:::{depends} ExplorerTableModel::headerData ExplorerTableModel::data ExplorerTableModel::setPosition WinrateDelegate::paint domain::san
{cref}`ExplorerTableModel::setPosition` replaces all the rows with one model reset. Each row represents a move from the explored position.

| Column | Data from the model |
| --- | --- |
| Move | The move in standard algebraic notation (SAN) for the explored position, from {cref}`domain::san`, under `Qt::DisplayRole` and `Qt::EditRole`. A move that isn't legal there shows its UCI text. |
| Popularity | The percentage of the position's games that were played with this move, under `Qt::DisplayRole` and `Qt::EditRole`. |
| Win Rates | The move's {cref}`PositionStats` under `Qt::UserRole`, which the delegate reads to draw the bar. |
:::

:::{depends} WinrateDelegate::paint StatsPainter::paint
{cref}`WinrateDelegate::paint` calls {cref}`StatsPainter::paint` to draw opaque white, grey and black segments for White wins, draws and Black wins.
:::

## How statistics reach the table

:::{depends} src/app/usecases/explore_position.cpp#request-position-statistics ExplorePosition::ExplorePosition ExplorePosition::explore ExplorerSession::explore
{cref}`ExplorePosition`, the use case exposed to presentation, follows the session itself. When {cref}`Session` emits {cref}`Session::positionChanged`, the use case reads the current position's key and asks {cref}`ExplorerSession` for its result. Whether the result is already stored or must be fetched, it comes back the same way. The session announces no change for the position it starts in, so the use case asks for that position when it is constructed. {cref}`ExplorePosition::explore` asks the explorer session to refresh the current position, even one with a stored result or a pending request.

```{literalinclude} ../../../src/app/usecases/explore_position.cpp
:language: cpp
:start-after: "[docs: request-position-statistics]"
:end-before: "[/docs: request-position-statistics]"
:dedent:
```
:::

:::{depends} src/app/session/explorer_session.cpp#answer-or-ask ExplorerSession ExplorerSession::ExplorerSession ExplorerSession::resultReady CompositionRoot::CompositionRoot
{cref}`ExplorerSession` holds the {cref}`OpeningExplorer` port, and nothing else calls it. {cref}`ExplorerSession::explore` answers a position that has a stored result at once: it emits {cref}`ExplorerSession::resultReady` with that result before it returns, and asks the port nothing. For a position whose request is pending it does nothing, since the reply will come through the same signal, so following the session never asks twice for one position while its first request is in flight. Otherwise it asks the port. {cref}`ExplorerSession::refresh` always asks the port. Both mark the key pending before calling {cref}`OpeningExplorer::explore`, which may answer during the call.

```{literalinclude} ../../../src/app/session/explorer_session.cpp
:language: cpp
:start-after: "[docs: answer-or-ask]"
:end-before: "[/docs: answer-or-ask]"
:dedent:
```
:::

:::{depends} CompositionRoot::CompositionRoot ExplorePosition::ExplorePosition ExplorerViewModel::ExplorerViewModel ExplorerViewModel::initConnections ExplorePosition::currentResult src/app/usecases/explore_position.cpp#match-explorer-replies
{cref}`ExplorerViewModel` displays results from the use case. The use case asks for the starting position while it is constructed, before the view model exists, and the port may answer before the request returns. The view model therefore subscribes to {cref}`ExplorePosition::explored` and then reads {cref}`ExplorePosition::currentResult`, the stored result for the session's current position, during construction. Both paths update the same table and summary. Otherwise the view model keeps showing its own last result while a new position loads.
:::

:::{depends} src/app/usecases/explore_position.cpp#request-position-statistics src/app/usecases/explore_position.cpp#match-explorer-replies src/app/session/explorer_session.cpp#answer-or-ask src/app/session/explorer_session.cpp#store-explorer-replies OpeningExplorer LichessExplorerService::explore LichessExplorerService::handleOpeningReply src/presentation/explorer/explorer_vm.cpp#update-explorer-table ExplorerTableModel::setPosition
Follow the numbered arrows for a successful lookup after a change to a position not yet fetched. Solid arrows are calls and dashed arrows are notifications. Steps 3 and 4 cross the App–Data boundary through the same {cref}`OpeningExplorer` port. For a position already fetched, the explorer session answers step 2 with step 5 at once, and steps 3 and 4 don't happen.

```{image} opening-explorer/opening-explorer-request-flow.svg
:alt: The app session notifies the app use case, which asks the app explorer session for the position. The explorer session requests stats across the OpeningExplorer port between App and Data, and the result comes back across the port. The explorer session stores it and announces it to the use case, which publishes the result for the current position to the presentation view model, and the view model updates the table.
:class: only-light
```

```{image} opening-explorer/opening-explorer-request-flow-dark.svg
:alt: The app session notifies the app use case, which asks the app explorer session for the position. The explorer session requests stats across the OpeningExplorer port between App and Data, and the result comes back across the port. The explorer session stores it and announces it to the use case, which publishes the result for the current position to the presentation view model, and the view model updates the table.
:class: only-dark
```
:::

:::{depends} src/app/usecases/explore_position.cpp#match-explorer-replies ExplorerSession::resultReady ExplorerSession::failed
{cref}`ExplorePosition` keeps no record of what it asked for. When {cref}`ExplorerSession` announces a result through {cref}`ExplorerSession::resultReady`, or a failure through {cref}`ExplorerSession::failed`, the use case reads the session's current position at that moment and passes the result or failure on only if its key matches. A reply for a position the user has left is not published, but it stays stored and is shown when the user returns to that position. The view model subscribes to results. The use case exposes {cref}`ExplorePosition::failed` for reporting errors.

```{literalinclude} ../../../src/app/usecases/explore_position.cpp
:language: cpp
:start-after: "[docs: match-explorer-replies]"
:end-before: "[/docs: match-explorer-replies]"
:dedent:
```
:::

:::{depends} src/app/usecases/explore_position.cpp#match-explorer-replies src/presentation/explorer/explorer_vm.cpp#update-explorer-table ExplorerViewModel::initConnections ExplorerViewModel::updatePositionSummary ExplorerComponent::ExplorerComponent ExplorerComponent::initConnections ExplorerComponent::updateSummaryLabel
On success, {cref}`ExplorePosition` forwards {cref}`ExplorePosition::explored(position)` to the view model. It fills the table through {cref}`ExplorerTableModel::setPosition` and formats the position's total games and result counts from the same reply. The component reads {cref}`ExplorerViewModel::positionSummary` on construction and again whenever {cref}`ExplorerViewModel::positionSummaryChanged` fires.

```{literalinclude} ../../../src/presentation/explorer/explorer_vm.cpp
:language: cpp
:start-after: "[docs: update-explorer-table]"
:end-before: "[/docs: update-explorer-table]"
:dedent:
```
:::

:::{depends} OpeningExplorer CompositionRoot CompositionRoot::CompositionRoot LichessExplorerService LichessExplorerService::explore LichessExplorerService::handleOpeningReply LichessRequestBuilder::buildApiUrl
{cref}`OpeningExplorer` is the driven port owned by the app layer. The composition root supplies {cref}`LichessExplorerService` as its runtime implementation and hands it to {cref}`ExplorerSession`. The adapter only fetches: every call sends a request to Lichess and parses the reply, and the adapter keeps no results, so a repeated call is a refresh. It sends the four fields of the position key as the **fen** query parameter. Each request carries Qt's default transfer timeout, 30 seconds without data, so a stalled request fails instead of leaving its position pending for ever. See {cref}`src/main/composition_root.cpp` and {cref}`src/app/ports/opening_explorer.h`.

The simplified port declaration shows the lookup method and both reply signals.

```cpp
class OpeningExplorer : public QObject {
    Q_OBJECT

public:
    virtual void explore(const domain::PositionKey &position) = 0;

signals:
    void explored(const csrt::domain::PositionMoves &position);
    void failed(const csrt::domain::PositionKey &position, const QString &message);
};
```
:::

## What the explorer session stores

:::{depends} PositionMoves ExplorerSession ExplorerSession::result ExplorerSession::isPending src/app/session/explorer_session.cpp#store-explorer-replies
A lookup asks for one position. Its {cref}`PositionMoves` result holds the position's key, its game statistics, and a list of immediate moves with their own statistics. {cref}`ExplorerSession` stores the latest successful result under that position's {cref}`PositionKey` for as long as the application runs, including positions the user has left. Every successful reply, an {cref}`OpeningExplorer::explored` signal, replaces the stored result for its key, whether or not it was asked for and in whatever order replies arrive. The explorer session also keeps the keys of requests still pending. A failure clears its key from the pending set and stores nothing, so an earlier result for the position stays. See {cref}`src/domain/explorer/position_moves.h`.

```{literalinclude} ../../../src/app/session/explorer_session.cpp
:language: cpp
:start-after: "[docs: store-explorer-replies]"
:end-before: "[/docs: store-explorer-replies]"
:dedent:
```
:::

:::{depends} PositionKey::operator== PositionKey::PositionKey src/app/session/explorer_session.cpp#answer-or-ask src/app/usecases/explore_position.cpp#match-explorer-replies
The key stores piece placement, side to move, castling rights and the en passant square together as one string. These are the first four fields of the FEN. Keys compare equal when that string matches, so positions with different halfmove and fullmove counters share a result. A position reached again at another move number is shown from its stored result, or waits for the request already pending for it, and {cref}`ExplorePosition` matches replies by key. See {cref}`src/domain/notation/position_key.h`.
:::

## What the tests verify

:::{depends} TestExplorerSession TestExplorePosition FakeOpeningExplorer
{cref}`tests/app/test_explorer_session.cpp` runs {cref}`ExplorerSession` on an in-memory {cref}`FakeOpeningExplorer`: which positions it asks the port for, which it answers from stored results, and how it stores replies and failures, in any order and even during the request. {cref}`tests/app/test_explore_position.cpp` runs {cref}`ExplorePosition` on a real {cref}`Session` and {cref}`ExplorerSession` over the same fake. The tests move the session to the positions they need by playing and undoing moves on it. The fake records requests and lets each test deliver replies and errors at controlled times.
:::

The [Test index](../../testing/test-index.md) lists each case and what it checks under {ref}`TestExplorerSession <test-index-testexplorersession>` and {ref}`TestExplorePosition <test-index-testexploreposition>`. The case for a reply that arrives during the request:

```{literalinclude} ../../../tests/app/test_explore_position.cpp
:language: cpp
:start-after: "[docs: test-reply-during-request]"
:end-before: "[/docs: test-reply-during-request]"
:dedent:
```

:::{depends} TestExplorerTableModel TestExplorerViewModel TestExplorerComponent FakeOpeningExplorer
The presentation tests check the model and view model, including a result stored before the view model was built, a row whose move has since become illegal, and a row whose move isn't legal in its own position, which shows its UCI text. The offscreen component tests deliver replies through the same fake explorer, then exercise the widget and inspect its label or header state.
:::

The [Test index](../../testing/test-index.md) lists each of their cases and what it checks, under {ref}`TestExplorerTableModel <test-index-testexplorertablemodel>`, {ref}`TestExplorerViewModel <test-index-testexplorerviewmodel>` and {ref}`TestExplorerComponent <test-index-testexplorercomponent>`.

From the repository root, build and run the focused suites.

```powershell
cmake --build --preset debug -j 8 --target test_explorer_session test_explore_position test_explorer_table_model test_explorer_vm test_explorer_component
ctest --preset debug -R '^(test_explore_position|test_explorer_(session|table_model|vm|component))$'
```
