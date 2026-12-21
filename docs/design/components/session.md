---
type: component-design
status: built
code-refs:
  csrt::application::ExplorePosition: 5f403a4bf940
  csrt::application::ExplorePosition::ExplorePosition: 1bf9c7e8d312
  csrt::application::ManageRepertoireFile: f6672f762ee5
  csrt::application::ManageRepertoireFile::newRepertoire: e9add55c3008
  csrt::application::ManageRepertoireFile::open: c8ceafce7ab1
  csrt::application::PlayOnBoard: d5741a2d5a52
  csrt::application::PlayOnBoard::PlayOnBoard: 2fa2bd511962
  csrt::application::PlayOnBoard::arrowsChanged: 99fa0a96ba08
  csrt::application::PlayOnBoard::positionChanged: 39b6c0ef6365
  csrt::application::Session: 7c6f59c714bb
  csrt::application::Session::Session: dfa09f432135
  csrt::application::Session::addArrow: 94716b5f5c3f
  csrt::application::Session::arrows: e7911751b4e5
  csrt::application::Session::arrowsChanged: 068ae4d2e6ae
  csrt::application::Session::board: f37463092efb
  csrt::application::Session::playMove: 6e130ec55ee5
  csrt::application::Session::positionChanged: 678d942fbde4
  csrt::application::Session::startFreshNavigation: f2350ad1c41b
  csrt::application::Session::undoMove: 17ee3b9c0b9d
  csrt::domain::Arrow: 22bdc426ec08
  csrt::root::CompositionRoot::CompositionRoot: 69f6ff39b953
  csrt::test::TestPlayOnBoard::moveClearsArrows: 90cba6b81c85
  src/app/session/session.cpp#clear-arrows-on-new-position: 07b73e93d79e
  tests/app/test_play_on_board.cpp#test-move-clears-arrows: 90cba6b81c85
---

# Session

:::{depends} Session Session::Session
The app-layer {cref}`Session` owns the current position and the arrows drawn on it.
It starts with the standard opening position and an empty arrow list. The
[Board and notation](board-and-notation.md) component supplies the chess rules and move history.
:::

## State and invariants

:::{depends} Session::board Session::arrows Session::addArrow domain::Arrow
Callers read the position through a const board reference that stays valid for the session's
lifetime. They read the arrows in insertion order. Each arrow is identified by its start square,
end square and kind, so reversing the endpoints gives a different arrow.
[ADR-0003](../../adr/0003-one-source-of-truth-for-every-piece-of-shared-state.md) records the
ownership rule.
:::

## Operations and notifications

:::{depends} Session::playMove Session::undoMove Session::addArrow
{cref}`Session::playMove` passes a UCI move to the
[board for legality checking](board-and-notation.md#operations-and-notifications).
{cref}`Session::undoMove` takes back the last move on that same board. Both return true after
announcing a new position. {cref}`Session::addArrow` appends a new arrow to the current position,
emits {cref}`Session::arrowsChanged`, and returns true.
:::

:::{depends} Session::startFreshNavigation src/app/session/session.cpp#clear-arrows-on-new-position
{cref}`Session::startFreshNavigation` restores the standard starting position with an empty
move history in one step. It announces the position once even if the board was already at
the start with no history or arrows.
:::

### Position change notifications

:::{depends} src/app/session/session.cpp#clear-arrows-on-new-position
On a successful move, undo or fresh navigation, the session clears any arrows before emitting
{cref}`Session::positionChanged`. A listener handling that signal can already read the new
position and an empty arrow list. If the list had arrows to clear, the session then emits
{cref}`Session::arrowsChanged`. Both emissions happen before the operation returns.

```{literalinclude} ../../../src/app/session/session.cpp
:language: cpp
:start-after: "[docs: clear-arrows-on-new-position]"
:end-before: "[/docs: clear-arrows-on-new-position]"
:dedent:
```
:::

## Collaborators

:::{depends} CompositionRoot::CompositionRoot PlayOnBoard::PlayOnBoard ExplorePosition::ExplorePosition ManageRepertoireFile::newRepertoire ManageRepertoireFile::open
The composition root supplies the same session to three use cases.

- {cref}`PlayOnBoard` relays position and arrow changes to the [Chessboard](../features/chessboard.md).
- {cref}`ExplorePosition` listens for position changes to drive the [Opening Explorer](../features/opening-explorer.md).
  Opening statistics belong to the [ExplorerSession](explorer-session.md).
- {cref}`ManageRepertoireFile` starts fresh navigation after a successful
  [New or Open](../features/repertoire-editor.md#how-a-file-becomes-active).

See the [Session API reference](../../api/app/session.md) for signatures.
:::

## Failure behaviour

:::{depends} Session::playMove Session::undoMove Session::addArrow
An illegal move, an undo with no move in the history, or an arrow equal to one already drawn
returns false and emits no signal. The caller can continue with the same position and arrows.
:::

## Tests

{ref}`TestSession <test-index-testsession>` covers fresh navigation.
{ref}`TestPlayOnBoard <test-index-testplayonboard>`,
{ref}`TestExplorePosition <test-index-testexploreposition>` and
{ref}`TestManageRepertoireFile <test-index-testmanagerepertoirefile>` exercise a real session
through the three use cases.

### Arrow clearing before position notification

:::{depends} tests/app/test_play_on_board.cpp#test-move-clears-arrows
{cref}`TestPlayOnBoard::moveClearsArrows` reads the arrows during the relayed
{cref}`PlayOnBoard::positionChanged` signal and checks that the list is already empty. It also
checks that the use case relays one {cref}`PlayOnBoard::arrowsChanged` signal.

```{literalinclude} ../../../tests/app/test_play_on_board.cpp
:language: cpp
:start-after: "[docs: test-move-clears-arrows]"
:end-before: "[/docs: test-move-clears-arrows]"
:dedent:
```
:::
