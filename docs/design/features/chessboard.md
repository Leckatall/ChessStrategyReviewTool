---
type: feature-design
status: built
code-refs:
  csrt::application::ExplorePosition: 5f403a4bf940
  csrt::application::ExplorePosition::ExplorePosition: 1bf9c7e8d312
  csrt::application::ExplorePosition::playMove: bfbf083b16e8
  csrt::application::PlayOnBoard: d5741a2d5a52
  csrt::application::PlayOnBoard::PlayOnBoard: 2fa2bd511962
  csrt::application::PlayOnBoard::arrowsChanged: 99fa0a96ba08
  csrt::application::PlayOnBoard::drawArrow: 002a6b3ebe19
  csrt::application::PlayOnBoard::legalTargetsFrom: 4f39fce7799d
  csrt::application::PlayOnBoard::playMove: b502873a4783
  csrt::application::PlayOnBoard::positionChanged: 39b6c0ef6365
  csrt::application::PlayOnBoard::undoMove: bed48b3c2fa9
  csrt::application::Session: 2973217b46b2
  csrt::application::Session::addArrow: 94716b5f5c3f
  csrt::application::Session::arrowsChanged: 068ae4d2e6ae
  csrt::application::Session::playMove: 6e130ec55ee5
  csrt::application::Session::positionChanged: 678d942fbde4
  csrt::application::Session::undoMove: 17ee3b9c0b9d
  csrt::domain::Arrow: 22bdc426ec08
  csrt::domain::Arrow::Kind: 46b0d08928f5
  csrt::domain::Arrow::Kind::Default: 46b0d08928f5
  csrt::domain::Board: fbd3d03e06a9
  csrt::domain::Board::Impl: 87db5700677a
  csrt::domain::Board::Impl::playMove: 1650df91b8c8
  csrt::domain::Board::Impl::undoMove: e7cdbf9bd2e5
  csrt::domain::Board::Impl::updateLegalMoves: d61a97367aae
  csrt::domain::Board::history: 3168e9e5385d
  csrt::domain::Board::legalMovesBetween: 897c468ec32c
  csrt::domain::Board::legalTargetsFrom: 5542438dd9be
  csrt::domain::Board::playMove: dc541a6fc25c
  csrt::domain::Board::setFen: cace7bd4bad0
  csrt::domain::Board::undoLastMove: 7a096ec0ec54
  csrt::domain::FEN: 62e866644290
  csrt::domain::FEN::value: a1c2e1404c71
  csrt::domain::FILE_COUNT: ac87fa19dbeb
  csrt::domain::RANK_COUNT: abf92fc44596
  csrt::domain::SQUARE_COUNT: ab72d2af94a5
  csrt::domain::Square: 8406789a7d67
  csrt::domain::UCIMove: 5db2684d6b92
  csrt::domain::UCIMove::from: 860d9bf235e6
  csrt::domain::UCIMove::to: 630c2fde7c78
  csrt::domain::UCIMove::value: a1c2e1404c71
  csrt::presentation::BoardViewModel: 3a45fa58d10c
  csrt::presentation::BoardViewModel::BoardViewModel: e73c9433d358
  csrt::presentation::BoardViewModel::changed: 704ad4bc1205
  csrt::presentation::BoardViewModel::handleArrowDrawn: 3a2846789874
  csrt::presentation::BoardViewModel::onPositionChanged: da6a170e00b5
  csrt::presentation::BoardViewModel::trySelect: 43b7ab88e994
  csrt::presentation::BoardViewModel::undoMove: a39f63fe56f6
  csrt::presentation::ExplorerViewModel: d57f7d6bcc4b
  csrt::presentation::ExplorerViewModel::initConnections: 11421638fb74
  csrt::root::CompositionRoot: c141189bae22
  csrt::root::CompositionRoot::CompositionRoot: 28bcb14aa2cb
  csrt::test::TestBoard: 127f96709a5b
  csrt::test::TestBoardGraphicsView: 180ff637c51e
  csrt::test::TestBoardStyle: 1f18ed0d67cd
  csrt::test::TestBoardViewModel: 43c171ad8f16
  csrt::test::TestPlayOnBoard: 169cb812000c
  csrt::test::TestPlayOnBoard::moveClearsArrows: 90cba6b81c85
  csrt::test::TestSquareLayout: 596dade5bc18
  csrt::ui::BoardComponent: 8eff6ccce09c
  csrt::ui::BoardComponent::BoardComponent: d758da099af1
  csrt::ui::BoardComponent::initConnections: deef767edd1c
  csrt::ui::BoardComponent::initLayout: 444d2d6e2f84
  csrt::ui::BoardGraphicsView: 9483458e5b71
  csrt::ui::BoardGraphicsView::BOARD_SCENE_SIZE: 21c5c1dfb575
  csrt::ui::BoardGraphicsView::BoardGraphicsView: 4d41b58698c8
  csrt::ui::BoardGraphicsView::DEFAULT_SIZE: 2f32b94f4c66
  csrt::ui::BoardGraphicsView::ITEM_ROLE_KEY: bd5dcb469e69
  csrt::ui::BoardGraphicsView::ItemRole: 54d8db3781b8
  csrt::ui::BoardGraphicsView::ItemRole::Arrow: 54d8db3781b8
  csrt::ui::BoardGraphicsView::ItemRole::Label: 54d8db3781b8
  csrt::ui::BoardGraphicsView::ItemRole::Piece: 54d8db3781b8
  csrt::ui::BoardGraphicsView::ItemRole::Selection: 54d8db3781b8
  csrt::ui::BoardGraphicsView::ItemRole::Square: 54d8db3781b8
  csrt::ui::BoardGraphicsView::ItemRole::Target: 54d8db3781b8
  csrt::ui::BoardGraphicsView::SQUARE_ID_KEY: fbaad8a990cd
  csrt::ui::BoardGraphicsView::SQUARE_SCENE_SIZE: 9a19a87a8245
  csrt::ui::BoardGraphicsView::addArrows: 5a2b8590e91b
  csrt::ui::BoardGraphicsView::addLabel: f6e53221fb6f
  csrt::ui::BoardGraphicsView::addPieces: 3f0e17cc05cc
  csrt::ui::BoardGraphicsView::addSelection: 813cdbe02215
  csrt::ui::BoardGraphicsView::arrowDrawn: 1bc92a2b4521
  csrt::ui::BoardGraphicsView::arrowPath: 75e56c057d0c
  csrt::ui::BoardGraphicsView::createSquares: d503e1d734e2
  csrt::ui::BoardGraphicsView::flip: db84fd5c81a3
  csrt::ui::BoardGraphicsView::layoutSquares: 369dcc4926c2
  csrt::ui::BoardGraphicsView::loadPieceRenderers: 656bf9abf710
  csrt::ui::BoardGraphicsView::m_flipped: 801b2956a6ea
  csrt::ui::BoardGraphicsView::m_style: 17fac9c7efa2
  csrt::ui::BoardGraphicsView::mousePressEvent: 631faef44c15
  csrt::ui::BoardGraphicsView::mouseReleaseEvent: 743ae52604b8
  csrt::ui::BoardGraphicsView::rebuild: d7ab08247139
  csrt::ui::BoardGraphicsView::resizeEvent: c188dbd669dc
  csrt::ui::BoardGraphicsView::sizeHint: a0cdd612d437
  csrt::ui::BoardGraphicsView::squareClicked: 73b126bd2c7c
  csrt::ui::BoardGraphicsView::squareOrigin: 7a5740614e73
  csrt::ui::BoardStyle: 1a98b081b63a
  csrt::ui::BoardStyle::arrowColour: fab7fc962902
  csrt::ui::BoardStyle::pieceResource: 1459d677d061
  csrt::ui::SquareLayout: d8ab181c5090
  csrt::ui::SquareLayout::setGeometry: 822e368212be
  src/app/session/session.cpp#clear-arrows-on-new-position: 07b73e93d79e
  src/app/usecases/explore_position.cpp#request-position-statistics: 3cbafbb0d0ae
  src/app/usecases/play_on_board.cpp#play-checked-move: b502873a4783
  src/domain/chess/board.cpp#load-fen: cace7bd4bad0
  src/presentation/board/board_vm.cpp#handle-square-click: 337373dde077
  src/ui/board/board_graphics_view.cpp#find-clicked-square: fff3f79481ee
  src/ui/board/board_graphics_view.cpp#no-context-menu: 02e390f15faa
  src/ui/board/board_graphics_view.cpp#no-scroll-bars-or-frame: 0bbd60613286
  src/ui/board/board_graphics_view.cpp#scale-to-viewport: c188dbd669dc
  src/ui/board/board_graphics_view.cpp#stack-by-role: 65e7618c547a
  tests/app/test_play_on_board.cpp#test-move-clears-arrows: 90cba6b81c85
---

# Chessboard

:::{depends} CompositionRoot::CompositionRoot
The chessboard and the Opening Explorer share the current position.
:::

## Using the board

### Play and undo moves

:::{depends} src/presentation/board/board_vm.cpp#handle-square-click BoardComponent::BoardComponent BoardComponent::initConnections Session::undoMove
:::

Click a piece that can move to highlight it and show dots on its targets. Click a dot to play the move immediately, or click the selected piece again to deselect it. **Undo** takes back the last move played from the board or the Opening Explorer. The label below the controls is a placeholder for move history.

:::{depends} Board::Impl::updateLegalMoves Board::legalMovesBetween src/app/usecases/play_on_board.cpp#play-checked-move Board::setFen
To castle, select the king and click the dot on the participating rook's square. When you move a pawn to the last rank, it promotes to a queen. [Loading a FEN](#how-the-domain-board-handles-moves-and-fen) is available through the domain API.
:::

### Draw arrows and flip the board

:::{depends} BoardGraphicsView::mouseReleaseEvent Arrow::Kind Session::addArrow BoardGraphicsView::m_flipped BoardGraphicsView::flip src/app/session/session.cpp#clear-arrows-on-new-position
:::

Right-drag between two squares to draw an arrow. Arrows share one style, and repeating a drag leaves the existing arrow in place. White starts at the bottom. **Flip** changes which side is at the bottom and keeps arrows attached to their squares. Playing or undoing a move clears the arrows.

## Who owns the board's state

Under [ADR-0003](../../adr/0003-one-source-of-truth-for-every-piece-of-shared-state.md), each piece of shared state has one owner. That owner changes the state and announces each change.

:::{depends} Session BoardGraphicsView BoardViewModel PlayOnBoard Board
```{image} chessboard/BoardComponents.svg
:alt: BoardComponent hosts BoardGraphicsView, which owns the orientation and scene. BoardViewModel holds selection and target squares and uses PlayOnBoard to access Session. Session owns the shared position and arrows and holds the domain Board, which tracks history and legal targets.
:class: only-light
```

```{image} chessboard/BoardComponents-dark.svg
:alt: BoardComponent hosts BoardGraphicsView, which owns the orientation and scene. BoardViewModel holds selection and target squares and uses PlayOnBoard to access Session. Session owns the shared position and arrows and holds the domain Board, which tracks history and legal targets.
:class: only-dark
```

| State | Owner | Shared with |
| --- | --- | --- |
| The current position | {cref}`application::Session`, which holds a {cref}`domain::Board` | {cref}`PlayOnBoard` and {cref}`ExplorePosition` |
| The arrows drawn on the position | {cref}`application::Session` | Only the board, so far |
| The moves played and the legal moves | {cref}`domain::Board` | Read through the session |
| The selected square and its targets | {cref}`presentation::BoardViewModel` | Nothing |
| The orientation, and a right-drag in progress | {cref}`ui::BoardGraphicsView` | Nothing |
| Colours, sizes and the piece set | {cref}`ui::BoardStyle`, held by the view | Nothing |

The view model never sees the orientation. It works in squares, and only the view knows where each square is on screen.
:::

:::{depends} CompositionRoot CompositionRoot::CompositionRoot ExplorePosition::ExplorePosition
The composition root builds one {cref}`Session` and passes it to {cref}`PlayOnBoard` and {cref}`ExplorePosition`. It passes the two use cases to {cref}`BoardViewModel` and {cref}`ExplorerViewModel`, respectively. The session announces successful moves through {cref}`Session::positionChanged`. See {cref}`src/main/composition_root.h`.
:::

:::{depends} PlayOnBoard
Under [ADR-0005](../../adr/0005-reach-the-app-layer-only-through-use-cases.md), the board view model reaches the app layer through {cref}`PlayOnBoard`, listed in the [app layer's API reference](../../api/app.md#use-cases). The use case supplies the reads and commands for the board and forwards {cref}`PlayOnBoard::positionChanged` and {cref}`PlayOnBoard::arrowsChanged` from the session.
:::

:::{depends} ExplorerViewModel::initConnections
{cref}`ExplorerViewModel` reaches the session through {cref}`ExplorePosition`.
:::

## How a click becomes a move

:::{depends} BoardComponent::initConnections BoardComponent::initLayout
{cref}`BoardComponent`, in {cref}`src/ui/board/`, hosts the board view, the Flip and Undo buttons and the move-history label. It connects the view's {cref}`squareClicked` and {cref}`arrowDrawn` signals and the Undo button to the view model, and the Flip button to the view.
:::

:::{depends} BoardGraphicsView::mousePressEvent src/presentation/board/board_vm.cpp#handle-square-click BoardViewModel::trySelect BoardViewModel::onPositionChanged
The view reports a left-button press on a square as {cref}`squareClicked(square)`. The view model decides what the click means:

| The clicked square is | The view model |
| --- | --- |
| A target of the selected piece | Clears the selection and asks {cref}`PlayOnBoard` to play the move. |
| The selected square | Clears the selection and emits {cref}`BoardViewModel::changed`. |
| A square whose piece has a legal move | Selects it, stores its targets and emits {cref}`BoardViewModel::changed`. |
| Any other square | Clears the selection and emits {cref}`BoardViewModel::changed`, if something was selected. |

The third rule also moves the selection from one piece to another. A piece of the side not to move has no legal moves, so it can't be selected.

```{literalinclude} ../../../src/presentation/board/board_vm.cpp
:language: cpp
:start-after: "[docs: handle-square-click]"
:end-before: "[/docs: handle-square-click]"
:dedent:
```
:::

:::{depends} src/app/usecases/play_on_board.cpp#play-checked-move PlayOnBoard::legalTargetsFrom Board::legalMovesBetween Board::Impl::updateLegalMoves ExplorePosition::playMove Session::playMove Board::playMove
The view model displays the targets from {cref}`PlayOnBoard::legalTargetsFrom`. When a target is clicked, {cref}`PlayOnBoard::playMove` asks {cref}`Board::legalMovesBetween(from, to)` for the UCI moves that join the selected squares. If the list is empty, the use case refuses the move. A single match is played as returned, including castling, which the lookup finds at the rook's square and returns as the king's two-square move. With multiple matches, the use case chooses the queen promotion. It passes the chosen move to {cref}`Session::playMove`, which delegates to the domain board.

The explorer passes UCI moves from its list to the session through {cref}`ExplorePosition::playMove`. {cref}`domain::Board::playMove` checks moves from both features against the current position's legal moves.

```{literalinclude} ../../../src/app/usecases/play_on_board.cpp
:language: cpp
:start-after: "[docs: play-checked-move]"
:end-before: "[/docs: play-checked-move]"
:dedent:
```
:::

:::{depends} BoardGraphicsView::mousePressEvent src/presentation/board/board_vm.cpp#handle-square-click src/app/usecases/play_on_board.cpp#play-checked-move PlayOnBoard::PlayOnBoard BoardViewModel::onPositionChanged BoardGraphicsView::rebuild
With e2 selected, a click on e4 starts the flow below. Solid arrows are calls, and dashed arrows are signals.

```{image} chessboard/BoardMove.svg
:alt: The view reports a click on e4. BoardViewModel asks PlayOnBoard to play e2 to e4, and PlayOnBoard passes e2e4 to Session. The session's positionChanged signal returns through the use case to the view model, which emits changed and the view rebuilds.
:class: only-light
```

```{image} chessboard/BoardMove-dark.svg
:alt: The view reports a click on e4. BoardViewModel asks PlayOnBoard to play e2 to e4, and PlayOnBoard passes e2e4 to Session. The session's positionChanged signal returns through the use case to the view model, which emits changed and the view rebuilds.
:class: only-dark
```
:::

:::{depends} src/presentation/board/board_vm.cpp#handle-square-click src/app/session/session.cpp#clear-arrows-on-new-position BoardViewModel::BoardViewModel BoardViewModel::onPositionChanged BoardGraphicsView::BoardGraphicsView BoardGraphicsView::rebuild
The view model clears the selection before asking for the move. A successful move changes the position and clears any arrows in the session. When {cref}`Session::positionChanged` reaches the view model, it clears selection and emits {cref}`BoardViewModel::changed`. The view then rebuilds its dynamic scene items. If the session had arrows, it emits {cref}`Session::arrowsChanged` after {cref}`Session::positionChanged`, which triggers a second rebuild. The [arrow-clearing test](#arrow-clearing-test) checks what listeners see during the first notification.
:::

## How the position is shared

:::{depends} ExplorerViewModel::initConnections ExplorePosition::ExplorePosition ExplorePosition::playMove src/app/usecases/explore_position.cpp#request-position-statistics BoardViewModel::undoMove PlayOnBoard::undoMove Session::undoMove Board::undoLastMove BoardViewModel::onPositionChanged PlayOnBoard::PlayOnBoard
The board and the explorer play moves through the same session. Undo goes from the board view model through {cref}`PlayOnBoard::undoMove` to {cref}`Session::undoMove`, which takes back the last move on the domain board. When the session emits {cref}`Session::positionChanged` after a move or undo, the board clears its selection. The explorer's use case asks for the new position's statistics, which arrive at once if they were fetched before.

See [how an explorer click becomes a move](opening-explorer.md#how-a-click-becomes-a-move) for the wiring from the table to the session.

```{image} chessboard/BoardSharedPosition.svg
:alt: The explorer view model sends moves to Session through ExplorePosition. BoardViewModel sends Undo through PlayOnBoard. Session notifies ExplorePosition and PlayOnBoard, which relays the signal to BoardViewModel.
:class: only-light
```

```{image} chessboard/BoardSharedPosition-dark.svg
:alt: The explorer view model sends moves to Session through ExplorePosition. BoardViewModel sends Undo through PlayOnBoard. Session notifies ExplorePosition and PlayOnBoard, which relays the signal to BoardViewModel.
:class: only-dark
```
:::

## How arrows are drawn and cleared

:::{depends} BoardGraphicsView::mousePressEvent BoardGraphicsView::mouseReleaseEvent src/ui/board/board_graphics_view.cpp#no-context-menu
A right-button press on a square stores that square as the start of an arrow. A right-button release on a different square emits {cref}`arrowDrawn(start, end)`. A release on the starting square, or off the board, draws nothing. The view turns off its context menu, so a right-click never opens a menu in the middle of a drag.
:::

:::{depends} BoardViewModel::handleArrowDrawn PlayOnBoard::drawArrow Session::addArrow PlayOnBoard::PlayOnBoard BoardViewModel::BoardViewModel
The view model passes the arrow to {cref}`PlayOnBoard::drawArrow`, which asks the session to add it. The session announces the new arrow, and the announcement comes back to the view the same way a move does.

```{image} chessboard/BoardArrows.svg
:alt: The view reports a finished right-drag. BoardViewModel asks PlayOnBoard to draw the arrow, and Session adds it. The arrowsChanged signal returns through the use case to the view model, which emits changed and the view rebuilds.
:class: only-light
```

```{image} chessboard/BoardArrows-dark.svg
:alt: The view reports a finished right-drag. BoardViewModel asks PlayOnBoard to draw the arrow, and Session adds it. The arrowsChanged signal returns through the use case to the view model, which emits changed and the view rebuilds.
:class: only-dark
```
:::

:::{depends} BoardGraphicsView::mouseReleaseEvent PlayOnBoard::drawArrow Session::addArrow
Each layer refuses what it can't use:

- The view emits {cref}`BoardGraphicsView::arrowDrawn` only for two different squares.
- {cref}`PlayOnBoard::drawArrow` refuses an arrow from a square to itself, so the rule holds for every caller, not just the view.
- {cref}`Session::addArrow` refuses an arrow equal to one already drawn. It returns false without emitting {cref}`Session::arrowsChanged`.
:::

:::{depends} src/app/session/session.cpp#clear-arrows-on-new-position
The session clears the arrows whenever the position changes. It clears them before it emits {cref}`Session::positionChanged`, so a listener reading the arrows during that signal sees none. It emits {cref}`Session::arrowsChanged` afterwards, and only if there were arrows to clear.

```{literalinclude} ../../../src/app/session/session.cpp
:language: cpp
:start-after: "[docs: clear-arrows-on-new-position]"
:end-before: "[/docs: clear-arrows-on-new-position]"
:dedent:
```
:::

:::{depends} domain::Arrow Arrow::Kind BoardStyle::arrowColour
An {cref}`domain::Arrow` holds a start square, an end square and an {cref}`Arrow::Kind`, in {cref}`src/domain/notation/arrow.h`. The kind says what the arrow is for. The only kind so far is {cref}`Arrow::Kind::Default`, for arrows the user draws. {cref}`BoardStyle::arrowColour` chooses each kind's colour.
:::

## How the scene is built

:::{depends} BoardGraphicsView::BoardGraphicsView BoardGraphicsView::createSquares BoardGraphicsView::layoutSquares BoardGraphicsView::flip BoardGraphicsView::rebuild BoardGraphicsView::ItemRole
{cref}`BoardGraphicsView`, in {cref}`src/ui/board/board_graphics_view.h`, is a `QGraphicsView` showing a scene it owns. The scene holds six kinds of item:

| Items | Created | {cref}`ItemRole` |
| --- | --- | --- |
| The 64 squares | Once, by the constructor | {cref}`ItemRole::Square` |
| The file letters and rank numbers | By the constructor, and again on each flip | {cref}`ItemRole::Label` |
| The selection highlight | On every {cref}`BoardViewModel::changed` | {cref}`ItemRole::Selection` |
| The target dots | On every {cref}`BoardViewModel::changed` | {cref}`ItemRole::Target` |
| The pieces | On every {cref}`BoardViewModel::changed` | {cref}`ItemRole::Piece` |
| The arrows | On every {cref}`BoardViewModel::changed` | {cref}`ItemRole::Arrow` |
:::

:::{depends} src/ui/board/board_graphics_view.cpp#stack-by-role BoardGraphicsView::ItemRole BoardGraphicsView::addLabel BoardGraphicsView::addSelection
Every item stores its role under {cref}`ITEM_ROLE_KEY`, and its role also sets how it stacks. {cref}`ItemRole` is listed bottom to top, and an item's Z value is its role's position in the list. Pieces draw over the selection and the target dots, arrows draw over the pieces, and a selection covers the label on its square. Reordering {cref}`ItemRole` changes the stacking.

```{literalinclude} ../../../src/ui/board/board_graphics_view.cpp
:language: cpp
:start-after: "[docs: stack-by-role]"
:end-before: "[/docs: stack-by-role]"
:dedent:
```
:::

:::{depends} BoardGraphicsView::squareOrigin BoardGraphicsView::flip BoardGraphicsView::layoutSquares
{cref}`squareOrigin(square)` is the only hand-written mapping between squares and the scene. It gives the top-left corner of a square in the scene, for the current orientation. The top-left square is a8 with White at the bottom and h1 when the board is flipped. {cref}`flip()` turns the orientation over, moves the 64 squares, recreates the labels and redraws the rest.
:::

:::{depends} src/ui/board/board_graphics_view.cpp#find-clicked-square BoardGraphicsView::createSquares BoardGraphicsView::squareOrigin BoardGraphicsView::resizeEvent BoardGraphicsView::flip
A click needs no second mapping. The view maps the cursor into the scene and looks for the square item under it. Each square item stores its square's index under {cref}`SQUARE_ID_KEY`.

```{image} chessboard/BoardCoordinates.svg
:alt: For drawing, a chess square maps to a scene position, which the view transform scales to the viewport. For hit-testing, the view maps a mouse position to the scene and reads the square item's stored ID. Resize changes the view transform. Flip changes where squares are placed in the scene.
:class: only-light
```

```{image} chessboard/BoardCoordinates-dark.svg
:alt: For drawing, a chess square maps to a scene position, which the view transform scales to the viewport. For hit-testing, the view maps a mouse position to the scene and reads the square item's stored ID. Resize changes the view transform. Flip changes where squares are placed in the scene.
:class: only-dark
```

```{literalinclude} ../../../src/ui/board/board_graphics_view.cpp
:language: cpp
:start-after: "[docs: find-clicked-square]"
:end-before: "[/docs: find-clicked-square]"
:dedent:
```
:::

:::{depends} BoardGraphicsView::loadPieceRenderers BoardGraphicsView::addPieces BoardGraphicsView::arrowPath BoardGraphicsView::addArrows
Pieces are `QGraphicsSvgItem`s. The view loads one `QSvgRenderer` per piece type when it is built, and every item of that type shares it. Each item is scaled to the width of a square. An arrow is a `QGraphicsPathItem`: a filled shape whose shaft starts at the centre of its first square and whose tip rests on the centre of its second.
:::

:::{depends} BoardGraphicsView::rebuild BoardGraphicsView::BoardGraphicsView
On every {cref}`BoardViewModel::changed`, the view deletes the selection, target, piece and arrow items and creates them again from the view model. It doesn't update them in place, because there are never more than 32 pieces and a few markers.
:::

## How the board fits its space

The board works with three sizes:

:::{depends} BoardGraphicsView::SQUARE_SCENE_SIZE BoardGraphicsView::BOARD_SCENE_SIZE BoardGraphicsView::DEFAULT_SIZE BoardGraphicsView::sizeHint src/ui/board/board_graphics_view.cpp#scale-to-viewport
- **The scene.** A square is {cref}`SQUARE_SCENE_SIZE` (100) scene units wide, and the scene is {cref}`BOARD_SCENE_SIZE`, eight squares by eight. These sizes set the drawing's coordinates, not its size on screen.
- **The preferred size.** {cref}`BoardGraphicsView::sizeHint()` asks for {cref}`DEFAULT_SIZE`, 400 × 400 pixels. Without it, `QGraphicsView` would ask for the scene's whole size.
- **The size on screen.** On every resize, the view scales the scene evenly so the board fills the shorter side of the viewport.

```{literalinclude} ../../../src/ui/board/board_graphics_view.cpp
:language: cpp
:start-after: "[docs: scale-to-viewport]"
:end-before: "[/docs: scale-to-viewport]"
:dedent:
```
:::

:::{depends} src/ui/board/board_graphics_view.cpp#no-scroll-bars-or-frame BoardComponent::initLayout SquareLayout::setGeometry src/ui/board/board_graphics_view.cpp#scale-to-viewport
The view has no scroll bars or frame. On its own it can take any shape, which would leave space beside or below the board. {cref}`BoardComponent` places it in a {cref}`SquareLayout`, in {cref}`src/ui/common/layouts/`, which gives its one widget the largest square that fits and centres it, leaving the rest of the cell to the component. The view is therefore always square, and the board fills it without a margin. {cref}`SquareLayout` lives in `common/` because nothing in it is specific to the board.
:::

## How the board looks

:::{depends} BoardStyle BoardGraphicsView::m_style
:::

{cref}`BoardStyle`, in {cref}`src/ui/board/board_style.h`, holds every choice about how the board looks. It is a plain struct, and its default member values are the standard look:

- The colours of the squares, the selection, the target dots and drawn arrows.
- The colours of the labels. By default each label takes the other square's colour, so it shows on its square.
- The target dot's radius and the arrow's shaft width, head width and head length. Their names end in `InSquares`, because they are fractions of a square's width.
- The labels' font, weight, size and padding. Names containing `Scene` are in scene units, so the labels shrink with the board.
- The piece set's resource folder. {cref}`pieceResource(type)` builds each piece's file name from it, such as `:/chess/w_pawn.svg`.
- {cref}`arrowColour(kind)`, which gives each {cref}`Arrow::Kind` its colour.

The view holds a default-constructed style, and nothing sets another one yet. To change the board's look, change the defaults.

## How the domain board handles moves and FEN

:::{depends} Board
{cref}`domain::Board`, in {cref}`src/domain/chess/board.h`, keeps a chess-library `chess::Board` in a private implementation object, {cref}`Board::Impl`, defined in {cref}`src/domain/chess/board.cpp`, instead of inheriting from it. Neither the library's names nor its header reach code that uses the board, as [ADR-0007](../../adr/0007-keep-the-chess-library-inside-the-domain.md) requires. A board can be moved but not copied.
:::

:::{depends} domain::FEN domain::UCIMove domain::Square
{cref}`domain::FEN`, {cref}`domain::UCIMove` and {cref}`domain::Square`, in {cref}`src/domain/notation/`, are value types that are checked when they are created and can't be changed afterwards. {cref}`domain::FEN` and {cref}`domain::UCIMove` keep their text as a private `std::string` instead of inheriting from it. A {cref}`domain::Square` keeps its index as a private `int`, from 0 for a1 to 63 for h8, and counts its file and rank from 0. Every constructor rejects input in the wrong format or off the board with `std::invalid_argument`, so every FEN, move and square that the board, the session and the explorer pass around is well-formed. There is no empty square: where a square may be missing, the code holds a `std::optional`. {cref}`FEN::value` and {cref}`UCIMove::value` read the text, for example to hand it to the chess library, and {cref}`UCIMove::from` and {cref}`UCIMove::to` give the move's squares. Well-formed is not the same as legal: the board still checks each move against the position, and the library can still reject a FEN, as described below.
:::

:::{depends} Board::playMove Board::Impl::playMove Board::Impl::updateLegalMoves Board::legalTargetsFrom Board::legalMovesBetween Board::undoLastMove Board::Impl::undoMove Board::history src/domain/chess/board.cpp#load-fen
- **Playing a move.** {cref}`Board::playMove` takes a move in UCI notation, turns it into a library move and passes it to {cref}`Board::Impl::playMove`. The library reads castling and en passant from the UCI move and the position, and the promotion piece from the move's last letter. The board checks that the exact move is in its legal-move list before passing it to the library. An illegal move leaves the position and history unchanged. After a successful move, the board records it in the move history and rebuilds the legal moves. The resulting FEN includes an en passant square only when the side to move can legally capture there.
- **Legal moves.** The board keeps the library's list of legal moves, and a map from each square to the squares its piece can move to. It rebuilds both after a successful move, undo or FEN load. {cref}`Board::legalTargetsFrom` reads the map, and {cref}`Board::legalMovesBetween` reads the list. The library describes castling as the king moving onto its own rook, so that rook's square is one of the king's targets.
- **Undoing a move.** {cref}`undoLastMove` takes the last move off the history and undoes it with the library's own move. The history keeps each move twice:
  - as UCI, for {cref}`Board::history`;
  - as the library's move, because the library undoes a move only by being given it in its own encoding, which can't be rebuilt from UCI once the move is played.
- **Loading a FEN.** On success, {cref}`setFen` replaces the position, clears the move history and rebuilds the legal targets. A rejected load can partially change the library board and clear its undo history. The domain board restores a saved copy on rejection, preserving the previous position, legal targets and ability to undo.

```{literalinclude} ../../../src/domain/chess/board.cpp
:language: cpp
:start-after: "[docs: load-fen]"
:end-before: "[/docs: load-fen]"
:dedent:
```
:::

:::{depends} FILE_COUNT RANK_COUNT SQUARE_COUNT BoardGraphicsView::BOARD_SCENE_SIZE BoardGraphicsView::createSquares
{cref}`src/domain/notation/square.h` names the board's dimensions, next to {cref}`domain::Square`: {cref}`FILE_COUNT`, {cref}`RANK_COUNT` and {cref}`SQUARE_COUNT`. The view uses them for the scene's size and to create one item for each square.
:::

## What the tests verify

:::{depends} TestBoard TestPlayOnBoard TestBoardViewModel TestBoardGraphicsView TestBoardStyle TestSquareLayout
The tests cover move and FEN handling, selection and arrow notifications, and the view's layout, hit-testing and style. The domain tests check that illegal moves leave the position unchanged. The use-case tests cover castling by the rook's square and automatic queen promotion. Tests of the use case and view model use a real {cref}`Session`. The widget tests run offscreen.
:::

From the repository root, build and run the board's tests.

```powershell
cmake --build --preset debug -j 8
ctest --preset debug -R '^test_(board|play_on_board|board_vm|board_graphics_view|board_style|square_layout)$'
```

(arrow-clearing-test)=
### Arrow clearing before position notification

:::{depends} tests/app/test_play_on_board.cpp#test-move-clears-arrows
{cref}`moveClearsArrows` reads the arrows inside the {cref}`Session::positionChanged` handler and checks that the list is already empty. It also checks that the move emits {cref}`Session::arrowsChanged` once.

```{literalinclude} ../../../tests/app/test_play_on_board.cpp
:language: cpp
:start-after: "[docs: test-move-clears-arrows]"
:end-before: "[/docs: test-move-clears-arrows]"
:dedent:
```
:::

### Test cases

The [Test index](../../testing/test-index.md) lists every case of the board's suites, with what it checks, its setup and its helpers: {ref}`TestBoard <test-index-testboard>`, {ref}`TestPlayOnBoard <test-index-testplayonboard>`, {ref}`TestBoardViewModel <test-index-testboardviewmodel>`, {ref}`TestBoardGraphicsView <test-index-testboardgraphicsview>`, {ref}`TestBoardStyle <test-index-testboardstyle>` and {ref}`TestSquareLayout <test-index-testsquarelayout>`.
