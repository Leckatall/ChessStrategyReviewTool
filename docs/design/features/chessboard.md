---
type: feature-design
status: built
code-refs:
  csrt::application::PlayOnBoard: d5741a2d5a52
  csrt::application::PlayOnBoard::PlayOnBoard: 2fa2bd511962
  csrt::application::PlayOnBoard::drawArrow: 002a6b3ebe19
  csrt::application::PlayOnBoard::legalTargetsFrom: 4f39fce7799d
  csrt::application::PlayOnBoard::undoMove: bed48b3c2fa9
  csrt::domain::Arrow::Kind::Default: 46b0d08928f5
  csrt::presentation::BoardViewModel: 3a45fa58d10c
  csrt::presentation::BoardViewModel::BoardViewModel: e73c9433d358
  csrt::presentation::BoardViewModel::changed: 704ad4bc1205
  csrt::presentation::BoardViewModel::handleArrowDrawn: 3a2846789874
  csrt::presentation::BoardViewModel::onPositionChanged: da6a170e00b5
  csrt::presentation::BoardViewModel::trySelect: 43b7ab88e994
  csrt::presentation::BoardViewModel::undoMove: a39f63fe56f6
  csrt::presentation::RepertoireFileViewModel::repertoireOpened: 26e8be080e57
  csrt::root::CompositionRoot::CompositionRoot: 69f6ff39b953
  csrt::test::TestBoardViewModel::clickOwnPieceSelects: 2b81943f2fed
  csrt::test::TestPlayOnBoard::playLegalMove: 68fb63e722de
  csrt::ui::BoardComponent: 81a0144bd51d
  csrt::ui::BoardComponent::BoardComponent: d758da099af1
  csrt::ui::BoardComponent::initConnections: deef767edd1c
  csrt::ui::BoardComponent::initLayout: 444d2d6e2f84
  csrt::ui::BoardComponent::showFromSide: 13492a37cc04
  csrt::ui::BoardGraphicsView: 94c5646be698
  csrt::ui::BoardGraphicsView::BOARD_SCENE_SIZE: 21c5c1dfb575
  csrt::ui::BoardGraphicsView::BoardGraphicsView: 4d41b58698c8
  csrt::ui::BoardGraphicsView::DEFAULT_SIZE: 2f32b94f4c66
  csrt::ui::BoardGraphicsView::ItemRole: 54d8db3781b8
  csrt::ui::BoardGraphicsView::SQUARE_SCENE_SIZE: 9a19a87a8245
  csrt::ui::BoardGraphicsView::addArrows: 5a2b8590e91b
  csrt::ui::BoardGraphicsView::addPieces: 3f0e17cc05cc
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
  csrt::ui::BoardGraphicsView::setFlipped: 52368b041d80
  csrt::ui::BoardGraphicsView::sizeHint: a0cdd612d437
  csrt::ui::BoardGraphicsView::squareOrigin: 7a5740614e73
  csrt::ui::BoardStyle: 1a98b081b63a
  csrt::ui::BoardStyle::arrowColour: fab7fc962902
  csrt::ui::BoardStyle::pieceResource: 1459d677d061
  csrt::ui::MainWindow::MainWindow: 757f4e90c235
  csrt::ui::SquareLayout: d8ab181c5090
  csrt::ui::SquareLayout::setGeometry: 822e368212be
  src/app/usecases/play_on_board.cpp#play-checked-move: b502873a4783
  src/presentation/board/board_vm.cpp#handle-square-click: 337373dde077
  src/ui/board/board_graphics_view.cpp#find-clicked-square: fff3f79481ee
  src/ui/board/board_graphics_view.cpp#no-context-menu: 02e390f15faa
  src/ui/board/board_graphics_view.cpp#no-scroll-bars-or-frame: 0bbd60613286
  src/ui/board/board_graphics_view.cpp#scale-to-viewport: c188dbd669dc
  src/ui/board/board_graphics_view.cpp#stack-by-role: 65e7618c547a
---

# Chessboard

:::{depends} BoardComponent::initConnections CompositionRoot::CompositionRoot
Players studying an opening can try moves, retrace the line and mark ideas with arrows. The
board interactions below use the same [Session](../components/session.md) as the
[Opening Explorer](opening-explorer.md), which follows the position being studied.
:::

## Goals and non-goals

:::{depends} BoardComponent::initConnections BoardViewModel::trySelect
:::

- Make legal destinations visible and let the player try or undo a move from the board.
- Let the player mark squares with arrows and view the position from either side.
- Keep opening statistics in the [Opening Explorer](opening-explorer.md) and repertoire
  recording in the [Repertoire editor](repertoire-editor.md).

## Using it

:::{depends} src/presentation/board/board_vm.cpp#handle-square-click BoardViewModel::trySelect BoardComponent::BoardComponent BoardComponent::initConnections
Click a movable piece to highlight it and show dots on its legal targets. Only pieces of the
side to move can be selected. Click another movable piece to switch the selection or click
the selected piece again to deselect it. Click a dot to play the move. **Undo** takes back the
latest move from either the board or the explorer. The label below the controls is a
placeholder for move history.
:::

:::{depends} PlayOnBoard::legalTargetsFrom src/app/usecases/play_on_board.cpp#play-checked-move
To castle, select the king and click the dot on the participating rook's square. A pawn
reaching the last rank promotes to a queen when played from the board. See
[Board and notation](../components/board-and-notation.md#operations-and-notifications) for
the legal targets and promotion choices available to the use case.
:::

:::{depends} BoardGraphicsView::mouseReleaseEvent BoardGraphicsView::m_flipped BoardGraphicsView::flip
Right-drag between two squares to draw an arrow. White starts at the bottom. **Flip** turns
the board over and keeps the arrows attached to their squares. Playing or undoing a move
clears the arrows under the [session's position change rule](../components/session.md#position-change-notifications).
:::

## Components and state

:::{depends} BoardComponent::initLayout BoardGraphicsView BoardViewModel PlayOnBoard::PlayOnBoard
```{diagram}
:alt: BoardComponent hosts BoardGraphicsView, which reads BoardViewModel. The view model uses PlayOnBoard to reach Session and its domain Board.
:unnumbered:

layer "UI" across @ui {
    component = component "BoardComponent" "Hosts the board and its controls."
    view = component "BoardGraphicsView" "Owns the scene, orientation and active drag."
}
layer "Presentation" @presentation {
    vm = component "BoardViewModel" "Owns selection and target dots."
}
layer "App" @app {
    play = component "PlayOnBoard" "Board commands, reads and signals."
    session = component "Session" "Owns the shared position and arrows."
}
layer "Domain" @domain {
    board = component "domain::Board" "Owns move history and legal targets."
}
vm under view
play under vm
board under session

component -> view "Hosts"
view -> vm "Reads state"
vm -> play "Uses"
play -> session "Uses"
session -> board "Holds"
```

| State | Owner |
| --- | --- |
| Current position and its arrows | [Session](../components/session.md) |
| Played moves and legal moves | [Board and notation](../components/board-and-notation.md) |
| Selected square and its targets | {cref}`BoardViewModel` |
| Orientation and right-drag in progress | {cref}`BoardGraphicsView` |
| Colours, sizes and the piece set | {cref}`BoardStyle`, held by the view |

The view model works in chess squares. The graphics view applies the orientation when it
places those squares on screen.
:::

:::{depends} BoardComponent::BoardComponent BoardComponent::initLayout BoardComponent::initConnections BoardViewModel::BoardViewModel PlayOnBoard::PlayOnBoard
{cref}`BoardComponent` hosts the view and controls. It sends Flip to the view and connects
square clicks, finished arrow drags and Undo to the view model. Under
[ADR-0005](../../adr/0005-reach-the-app-layer-only-through-use-cases.md), the view model uses
{cref}`PlayOnBoard` for reads and commands and receives position and arrow notifications
through it. See the [PlayOnBoard API reference](../../api/app/play-on-board.md).
:::

:::{depends} MainWindow::MainWindow BoardComponent::showFromSide BoardGraphicsView::setFlipped
After [New or Open](repertoire-editor.md#how-a-file-becomes-active), the main window routes
{cref}`RepertoireFileViewModel::repertoireOpened` to {cref}`BoardComponent::showFromSide`.
It asks {cref}`BoardGraphicsView::setFlipped` to put the repertoire's colour at the bottom.
The view flips only if it was showing the other side.
:::

## Flows

### How a click becomes a move

:::{depends} BoardGraphicsView::mousePressEvent src/presentation/board/board_vm.cpp#handle-square-click BoardViewModel::trySelect PlayOnBoard::legalTargetsFrom
The view reports a left-button press on a square. The view model interprets it in this order.

| Clicked square | View model response |
| --- | --- |
| A target of the selected piece | Clear the selection and ask the use case to play the move. |
| The selected square | Clear the selection and notify the view. |
| A square with legal targets | Select the piece, store its targets and notify the view. |
| Any other square | Clear an existing selection and notify the view if it changed. |
:::

:::{depends} src/app/usecases/play_on_board.cpp#play-checked-move PlayOnBoard::PlayOnBoard BoardViewModel::BoardViewModel BoardViewModel::onPositionChanged BoardGraphicsView::rebuild
For a target click, the use case looks up the [legal moves between the two squares](../components/board-and-notation.md#operations-and-notifications),
then passes one UCI move to the session. The diagram follows e2–e4. The view model clears its
selection when the position notification arrives and tells the view to rebuild. The
[session clears arrows before that notification](../components/session.md#position-change-notifications),
so the rebuild already shows the position without the old arrows. If the session follows up
with an arrow notification, the view rebuilds again.

```{diagram}
:alt: With e2 selected, clicking e4 prompts PlayOnBoard to send e2e4 to Session. The position change returns through the use case and view model so the view rebuilds.
:numbered:

view = component "BoardGraphicsView" "Owns the scene, orientation and active drag." "UI" @ui_box
vm = component "BoardViewModel" "Owns selection and target dots." "Presentation" @presentation_box
play = component "PlayOnBoard" "Board commands, reads and signals." "App" @app_box
session = component "Session" "Owns the shared position and arrows." "App" @app_box

view -> vm "squareClicked(e4)" notification
vm -> play "playMove(e2, e4)"
play -> session "playMove(e2e4)"
session -> play "positionChanged" notification
play -> vm "positionChanged" notification
vm -> view "changed → rebuild" notification
```
:::

### How the position is shared

:::{depends} CompositionRoot::CompositionRoot BoardViewModel::undoMove PlayOnBoard::undoMove PlayOnBoard::PlayOnBoard BoardViewModel::onPositionChanged
Undo follows the same route from the board view model through the use case to the session.
Because both features [play on the same session board](../components/session.md#collaborators),
Undo can take back a move played from the explorer. A successful move or undo clears the
board selection and updates the [Opening Explorer](opening-explorer.md) to the new position.
The same listeners run when the [session starts fresh navigation](../components/session.md#operations-and-notifications),
even if the position was already on screen.

```{diagram}
:alt: The explorer plays through ExplorePosition and the board undoes through PlayOnBoard. Session notifies both use cases, and PlayOnBoard relays the change to BoardViewModel.
:unnumbered:

explorer = component "ExplorerViewModel" "Shows position statistics." "Presentation" @presentation_box
explore = component "ExplorePosition" "Explorer commands and lookups." "App" @app_box
vm = component "BoardViewModel" "Owns selection and target dots." "Presentation" @presentation_box
play = component "PlayOnBoard" "Board commands, reads and signals." "App" @app_box
session = component "Session" "Owns the shared position and arrows." "App" @app_box

explorer -> explore "Play a listed move"
explore -> session "Play the move"
vm -> play "Undo"
play -> session "Undo the last move"
session -> play "positionChanged" notification
play -> vm "positionChanged" notification
session -> explore "positionChanged" notification
```
:::

### How arrows are drawn and cleared

:::{depends} BoardGraphicsView::mousePressEvent BoardGraphicsView::mouseReleaseEvent src/ui/board/board_graphics_view.cpp#no-context-menu BoardViewModel::handleArrowDrawn PlayOnBoard::drawArrow PlayOnBoard::PlayOnBoard BoardViewModel::BoardViewModel
A right press stores the start square. Releasing over a different square sends the two
squares to the view model, which asks {cref}`PlayOnBoard::drawArrow` to add a default arrow.
The view disables its context menu so it cannot interrupt the drag. The use case also checks
that the endpoints differ. When the [session accepts an arrow](../components/session.md#operations-and-notifications),
the notification returns through the use case and redraws the board.

```{diagram}
:alt: A right-drag from e2 to e4 sends an arrow through BoardViewModel and PlayOnBoard to Session. The change notification follows the same path back to the view.
:numbered:

view = component "BoardGraphicsView" "Owns the scene, orientation and active drag." "UI" @ui_box
vm = component "BoardViewModel" "Owns selection and target dots." "Presentation" @presentation_box
play = component "PlayOnBoard" "Board commands, reads and signals." "App" @app_box
session = component "Session" "Owns the shared position and arrows." "App" @app_box

view -> vm "arrowDrawn(e2, e4)" notification
vm -> play "drawArrow"
play -> session "addArrow"
session -> play "arrowsChanged" notification
play -> vm "arrowsChanged" notification
vm -> view "changed → rebuild" notification
```
:::

## Details

### How the scene is built

:::{depends} BoardGraphicsView::BoardGraphicsView BoardGraphicsView::createSquares BoardGraphicsView::layoutSquares BoardGraphicsView::flip BoardGraphicsView::rebuild src/ui/board/board_graphics_view.cpp#stack-by-role
The view creates 64 square items once and lays out the coordinates at construction and on
each flip. It recreates the selection highlight, target dots, pieces and arrows on each
{cref}`BoardViewModel::changed`. Each item stores its {cref}`ItemRole`, which also sets the
stacking order. From bottom to top the roles are square, label, selection, target, piece and
arrow.
:::

:::{depends} BoardGraphicsView::squareOrigin BoardGraphicsView::flip BoardGraphicsView::layoutSquares src/ui/board/board_graphics_view.cpp#find-clicked-square BoardGraphicsView::createSquares
For drawing, {cref}`BoardGraphicsView::squareOrigin` maps a square to its top-left corner in
the scene. The top-left square is a8 with White at the bottom and h1 after a flip. For hit
testing, the view maps the pointer into the scene, finds the square item and reads its stored ID.

```{diagram}
:alt: Drawing maps chess squares into the scene and then into viewport pixels. Hit testing maps viewport pixels into the scene and reads the hit square's ID. Resizing changes the view transform and flipping moves the square items.
:unnumbered:

resize = component "Resize" "Scales the scene to fit the viewport." @ui_box
viewport = component "Viewport pixels" "Mouse events arrive here." @presentation_box
scene = component "Scene coordinates" "64 square items store square IDs." @presentation_box
squares = component "Chess squares" "Selection, pieces and arrows use square IDs." @presentation_box
flip = component "Flip" "Switches the board's orientation." @ui_box

viewport -> scene "mapToScene()"
scene -> squares "Read the hit square's ID"
squares -> scene "squareOrigin() places items"
scene -> viewport "Apply the view transform"
resize -> viewport "Set the transform"
flip -> scene "Reposition square items"
```
:::

:::{depends} BoardGraphicsView::loadPieceRenderers BoardGraphicsView::addPieces BoardGraphicsView::arrowPath BoardGraphicsView::addArrows
Each piece type shares a single `QSvgRenderer`. A piece is scaled to the width of one square,
and an arrow is a filled shape joining the centres of its two squares.
:::

### How the board fits its space

:::{depends} BoardGraphicsView::SQUARE_SCENE_SIZE BoardGraphicsView::BOARD_SCENE_SIZE BoardGraphicsView::DEFAULT_SIZE BoardGraphicsView::sizeHint src/ui/board/board_graphics_view.cpp#scale-to-viewport src/ui/board/board_graphics_view.cpp#no-scroll-bars-or-frame BoardComponent::initLayout SquareLayout::setGeometry
The scene uses 100 units per square. The view asks for 400 × 400 pixels and scales the scene
uniformly to the viewport's shorter side on each resize. {cref}`SquareLayout` centres the view
in the largest square that fits its grid cell. The view has no frame or scroll bars, so the
board fills the square viewport.
:::

### How the board looks

:::{depends} BoardStyle BoardGraphicsView::m_style BoardGraphicsView::BoardGraphicsView
The view default-constructs its {cref}`BoardStyle`, so edit the member defaults to change
the standard look. Labels use the opposite square colour for contrast. Marker sizes are
fractions of a square, and the label sizes and padding use scene units so they scale with
the board.

{cref}`BoardStyle::pieceResource` builds paths such as `:/chess/w_pawn.svg` from the configured
piece-set folder. {cref}`BoardStyle::arrowColour` maps each arrow kind to its colour.
{cref}`Arrow::Kind::Default`, the only kind, uses the colour for player-drawn arrows.
:::

## Failure behaviour

:::{depends} BoardGraphicsView::mousePressEvent BoardGraphicsView::mouseReleaseEvent src/presentation/board/board_vm.cpp#handle-square-click BoardViewModel::trySelect src/app/usecases/play_on_board.cpp#play-checked-move BoardViewModel::handleArrowDrawn BoardViewModel::undoMove
A press outside the board is ignored. Clicking a square with no legal targets clears any
selection unless it is itself a target of the current selection. A drag ending off the
board or on its start square draws nothing. Repeating a drag leaves the existing arrow in
place under the [session's duplicate rule](../components/session.md#failure-behaviour).

The board shows no error message when the use case refuses a move or Undo has no move to
take back. A refused move leaves the displayed position as it was. If a target click
reaches that branch, the view model has already cleared its selection and waits for a
change notification before the view redraws.
:::

## Design decisions

:::{depends} src/app/usecases/play_on_board.cpp#play-checked-move BoardGraphicsView::rebuild BoardGraphicsView::squareOrigin src/ui/board/board_graphics_view.cpp#find-clicked-square SquareLayout::setGeometry
:::

- The board offers a single promotion choice: the use case selects the queen when the
  [board returns several promotion moves](../components/board-and-notation.md#operations-and-notifications).
- The view rebuilds its dynamic scene items on change. A full redraw handles at most 32
  pieces plus the selection, targets and arrows.
- Drawing and hit testing share the scene's square items. The view writes the square-to-scene
  mapping once and reads the stored square ID for clicks.
- The square layout lives in the shared UI layouts because its geometry works for any
  widget that needs a centred square.

## Tests

:::{depends} TestPlayOnBoard::playLegalMove TestBoardViewModel::clickOwnPieceSelects tests/CMakeLists.txt
The use-case and view-model suites use a real board session, so they exercise selection,
play and undo against actual positions. CTest runs the widget tests offscreen.
:::

The use-case tests cover castling by the rook's square and queen promotion, and the widget
tests cover hit testing, drawing, styling and layout. See
{ref}`TestPlayOnBoard <test-index-testplayonboard>`,
{ref}`TestBoardViewModel <test-index-testboardviewmodel>`,
{ref}`TestBoardGraphicsView <test-index-testboardgraphicsview>`,
{ref}`TestBoardStyle <test-index-testboardstyle>` and
{ref}`TestSquareLayout <test-index-testsquarelayout>`.

For selection and orientation across file commands, see
{ref}`TestFileCommandsOnViews <test-index-testfilecommandsonviews>` and
{ref}`TestMainWindow <test-index-testmainwindow>`.

## Design changes

- **2026-12-06.** A graphics scene replaced the table view so the board could draw arrows
  across square boundaries. The previous delegate painted one cell at a time.

## Related

[Session](../components/session.md) covers shared state and notification order.
[Board and notation](../components/board-and-notation.md) covers move legality and FEN.
[Opening Explorer](opening-explorer.md) follows the current position to its statistics.
