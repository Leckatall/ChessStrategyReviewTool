---
type: component-design
status: built
code-refs:
  csrt::application::ExplorePosition::ExplorePosition: 1bf9c7e8d312
  csrt::application::ExplorePosition::explore: 4e97174d484b
  csrt::application::ExplorerSession: 7540e5819024
  csrt::application::ExplorerSession::ExplorerSession: dba69532dcaa
  csrt::application::ExplorerSession::explore: 4726a04cb6b8
  csrt::application::ExplorerSession::failed: ed3359d86405
  csrt::application::ExplorerSession::isPending: 9de1187ad3be
  csrt::application::ExplorerSession::refresh: 9c374919d9a4
  csrt::application::ExplorerSession::result: 256e6fb3037d
  csrt::application::ExplorerSession::resultReady: 389c50fba6e2
  csrt::application::OpeningExplorer: a92b115c459a
  csrt::domain::PositionKey: 63b7677b306e
  csrt::domain::PositionKey::PositionKey: 98b8f882417f
  csrt::domain::PositionKey::operator==: e0125927cad9
  csrt::domain::PositionMoves: f3ecbab08ee1
  csrt::root::CompositionRoot::CompositionRoot: 28bcb14aa2cb
  src/app/session/explorer_session.cpp#answer-or-ask: 0b61c4343549
  src/app/session/explorer_session.cpp#store-explorer-replies: 366774733d0d
  src/app/usecases/explore_position.cpp#request-position-statistics: 3cbafbb0d0ae
---

# ExplorerSession

:::{depends} ExplorerSession src/app/session/explorer_session.cpp#store-explorer-replies
{cref}`ExplorerSession` owns the latest successful opening statistics for each position and
announces replies from the explorer port. The [Opening Explorer feature](../features/opening-explorer.md)
follows these replies through to the table and summary.
:::

## State and invariants

:::{depends} ExplorerSession::isPending PositionMoves PositionKey::PositionKey PositionKey::operator== src/app/session/explorer_session.cpp#answer-or-ask src/app/session/explorer_session.cpp#store-explorer-replies
The session starts with an empty result map and pending set. Each stored {cref}`PositionMoves`
contains the position's key, game counts and immediate moves with their own counts. Results
remain available for the application's lifetime, including after the player leaves the position.

A {cref}`PositionKey` compares the first four fields of the FEN as text: piece placement, side
to move, castling rights and the en passant square. Positions that differ only in the halfmove
clock or fullmove number share a stored result and pending key.

{cref}`ExplorerSession::isPending` reports whether the key is in the set. The set has one entry
per key, including when refreshes overlap. The next success or failure for that key clears the
entry, even if another request for it is still in flight.
:::

## Operations and notifications

### Answer or ask

:::{depends} src/app/session/explorer_session.cpp#answer-or-ask
| Operation | What the caller observes |
| --- | --- |
| {cref}`ExplorerSession::result` | Reads a copy of the stored result, or returns an empty optional. |
| {cref}`ExplorerSession::explore` | Emits {cref}`ExplorerSession::resultReady` before returning if a result is stored, even during a refresh. With no result, it returns immediately if the key is pending and asks the port if the key is idle. |
| {cref}`ExplorerSession::refresh` | Always asks the port, including for a key with a stored result or an outstanding request. It marks the key pending first, so a reply during the call can clear it. |
:::

### When a reply arrives

:::{depends} src/app/session/explorer_session.cpp#store-explorer-replies
Every success clears the pending key, stores the result and then emits
{cref}`ExplorerSession::resultReady`. Listeners can read the new result during the notification.
The most recently received success for a key replaces the previous one regardless of request order.
A success without a matching request also updates the result.
:::

## Collaborators

:::{depends} CompositionRoot::CompositionRoot ExplorerSession::ExplorerSession ExplorePosition::ExplorePosition ExplorePosition::explore src/app/usecases/explore_position.cpp#request-position-statistics
The composition root gives the session the {cref}`OpeningExplorer` port. The explorer session
is the port's sole caller and subscribes to both reply signals. The
[Opening Explorer use case](../features/opening-explorer.md#how-statistics-reach-the-table) asks
this session for statistics when the board position changes. {cref}`ExplorePosition::explore`
asks the session to refresh the current position. For signatures, see the
[ExplorerSession API](../../api/app/explorer-session.md) and [OpeningExplorer API](../../api/app/opening-explorer.md).
:::

## Failure behaviour

:::{depends} src/app/session/explorer_session.cpp#store-explorer-replies src/app/session/explorer_session.cpp#answer-or-ask
A failure clears the pending key and emits {cref}`ExplorerSession::failed` with the key and error
message. A previously stored result remains readable. After the failure, an ordinary lookup
asks again if there is no stored result. An explicit refresh asks again in either case.
:::

## Tests

{ref}`TestExplorerSession <test-index-testexplorersession>` in the Test index.
