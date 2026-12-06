# Chessboard

The chessboard shows the current position shared with the Opening Explorer and repertoire.

## Using the board

### Play and undo moves

Click a piece that can move to highlight it and show dots on its targets. Click a dot to play the move immediately, or click the selected piece again to deselect it. **Undo** takes back the last move played from the board, the Opening Explorer or the repertoire. The label below the controls is a placeholder for move history.

### Draw arrows and flip the board

Right-drag between two squares to draw an arrow. Arrows share one style, and repeating a drag leaves the existing arrow in place. White starts at the bottom. **Flip** changes which side is at the bottom and keeps arrows attached to their squares. Playing or undoing a move clears the arrows.

:::{note}
**Current move limitations.** For castling, the target dot appears on the rook's square, and clicking it moves only the king onto that square. A pawn that reaches the last rank stays a pawn. [Loading a FEN](#how-the-domain-board-handles-moves-and-fen) is available through the domain API.
:::

## Who owns the board's state

Under [ADR-0003](../adr/0003-one-source-of-truth-for-every-piece-of-shared-state.md), each piece of shared state has one owner. That owner changes the state and announces each change.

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
| The current position | `application::Session`, which holds a `domain::Board` | The explorer and repertoire view models |
| The arrows drawn on the position | `application::Session` | Only the board, so far |
| The moves played and the legal moves | `domain::Board` | Read through the session |
| The selected square and its targets | `presentation::BoardViewModel` | Nothing |
| The orientation, and a right-drag in progress | `ui::BoardGraphicsView` | Nothing |
| Colours, sizes and the piece set | `ui::BoardStyle`, held by the view | Nothing |

The view model never sees the orientation. It works in squares, and only the view knows where each square is on screen.

The composition root builds one `Session` and hands it to everything that uses the position. `PlayOnBoard` is built on the session, and `BoardViewModel` on `PlayOnBoard`. `ExplorerViewModel` and `RepertoireViewModel` take the same session. A move played from any of them reaches all of them through the session's `positionChanged` signal. See `src/main/composition_root.h`.

Under [ADR-0005](../adr/0005-reach-the-app-layer-only-through-use-cases.md), the board view model reaches the app layer through [`PlayOnBoard`](../api/app.md#use-cases). The use case supplies the reads and commands for the board and forwards `positionChanged` and `arrowsChanged` from the session.

`ExplorerViewModel` and `RepertoireViewModel` still call `Session` directly. The [Layering design](../architecture/layering-design.md#todays-code-compared-with-this-design) lists this as remaining debt.

## How a click becomes a move

`BoardComponent`, in `src/ui/board/`, hosts the board view, the Flip and Undo buttons and the move-history label. It connects the view's `squareClicked` and `arrowDrawn` signals and the Undo button to the view model, and the Flip button to the view.

The view reports a left-button press on a square as `squareClicked(square)`. The view model decides what the click means:

| The clicked square is | The view model |
| --- | --- |
| A target of the selected piece | Clears the selection and asks `PlayOnBoard` to play the move. |
| The selected square | Clears the selection and emits `changed`. |
| A square whose piece has a legal move | Selects it, stores its targets and emits `changed`. |
| Any other square | Clears the selection and emits `changed`, if something was selected. |

The third rule also moves the selection from one piece to another. A piece of the side not to move has no legal moves, so it can't be selected.

```{literalinclude} ../../src/presentation/viewmodels/board_viewmodel.cpp
:language: cpp
:start-after: "[docs: handle-square-click]"
:end-before: "[/docs: handle-square-click]"
:dedent:
```

`PlayOnBoard::playMove` checks whether the destination is in `legalTargetsFrom(from)`. It then builds a UCI move from those two squares and passes it to the session. The lookup retains only the source and destination of each generated move, so it loses details such as the choice of promotion piece. The explorer and repertoire pass UCI moves from their own lists directly to `Session::playMove`, which delegates to the domain board.

```{literalinclude} ../../src/app/usecases/play_on_board.cpp
:language: cpp
:start-after: "[docs: play-checked-move]"
:end-before: "[/docs: play-checked-move]"
:dedent:
```

With e2 selected, a click on e4 starts the flow below. Solid arrows are calls, and dashed arrows are signals.

```{image} chessboard/BoardMove.svg
:alt: The view reports a click on e4. BoardViewModel asks PlayOnBoard to play e2 to e4, and PlayOnBoard passes e2e4 to Session. The session's positionChanged signal returns through the use case to the view model, which emits changed and the view rebuilds.
:class: only-light
```

```{image} chessboard/BoardMove-dark.svg
:alt: The view reports a click on e4. BoardViewModel asks PlayOnBoard to play e2 to e4, and PlayOnBoard passes e2e4 to Session. The session's positionChanged signal returns through the use case to the view model, which emits changed and the view rebuilds.
:class: only-dark
```

The view model clears the selection before asking for the move. A successful move changes the position and clears any arrows in the session. When `positionChanged` reaches the view model, it clears selection and emits `changed`. The view then rebuilds its dynamic scene items. If the session had arrows, it emits `arrowsChanged` after `positionChanged`, which triggers a second rebuild. The [arrow-clearing test](#arrow-clearing-test) checks what listeners see during the first notification.

## How the position is shared

The explorer and repertoire play moves through the same session. Undo goes from the board view model through `PlayOnBoard::undoMove` to `Session::undoMove`, which takes back the last move on the domain board. All three routes converge on `positionChanged`, so the board clears any selection, the explorer requests statistics for the new position, and the repertoire updates its move list.

```{image} chessboard/BoardSharedPosition.svg
:alt: The explorer and repertoire send moves to Session directly. BoardViewModel sends Undo through PlayOnBoard. Session notifies the explorer and repertoire directly and notifies BoardViewModel through PlayOnBoard.
:class: only-light
```

```{image} chessboard/BoardSharedPosition-dark.svg
:alt: The explorer and repertoire send moves to Session directly. BoardViewModel sends Undo through PlayOnBoard. Session notifies the explorer and repertoire directly and notifies BoardViewModel through PlayOnBoard.
:class: only-dark
```

## How arrows are drawn and cleared

A right-button press on a square stores that square as the start of an arrow. A right-button release on a different square emits `arrowDrawn(start, end)`. A release on the starting square, or off the board, draws nothing. The view turns off its context menu, so a right-click never opens a menu in the middle of a drag.

The view model passes the arrow to `PlayOnBoard::drawArrow`, which asks the session to add it. The session announces the new arrow, and the announcement comes back to the view the same way a move does.

```{image} chessboard/BoardArrows.svg
:alt: The view reports a finished right-drag. BoardViewModel asks PlayOnBoard to draw the arrow, and Session adds it. The arrowsChanged signal returns through the use case to the view model, which emits changed and the view rebuilds.
:class: only-light
```

```{image} chessboard/BoardArrows-dark.svg
:alt: The view reports a finished right-drag. BoardViewModel asks PlayOnBoard to draw the arrow, and Session adds it. The arrowsChanged signal returns through the use case to the view model, which emits changed and the view rebuilds.
:class: only-dark
```

Each layer refuses what it can't use:

- The view emits `arrowDrawn` only for two different squares.
- `PlayOnBoard::drawArrow` refuses an arrow from a square to itself, so the rule holds for every caller, not just the view.
- `Session::addArrow` refuses an arrow equal to one already drawn. It returns false without emitting `arrowsChanged`.

The session clears the arrows whenever the position changes. It clears them before it emits `positionChanged`, so a listener reading the arrows during that signal sees none. It emits `arrowsChanged` afterwards, and only if there were arrows to clear.

```{literalinclude} ../../src/app/session/session.cpp
:language: cpp
:start-after: "[docs: clear-arrows-on-new-position]"
:end-before: "[/docs: clear-arrows-on-new-position]"
:dedent:
```

An arrow is a `domain::Arrow`: a start square, an end square and an `ArrowKind`, in `src/domain/chess/arrow.h`. The kind says what the arrow is for, and the only kind so far is `Default`. The domain holds nothing about appearance: `BoardStyle::arrowColour` chooses each kind's colour.

## How the scene is built

`BoardGraphicsView`, in `src/ui/board/board_graphics_view.h`, is a `QGraphicsView` showing a scene it owns. The scene holds six kinds of item:

| Items | Created | `ItemRole` |
| --- | --- | --- |
| The 64 squares | Once, by the constructor | `Square` |
| The file letters and rank numbers | By the constructor, and again on each flip | `Label` |
| The selection highlight | On every `changed` | `Selection` |
| The target dots | On every `changed` | `Target` |
| The pieces | On every `changed` | `Piece` |
| The arrows | On every `changed` | `Arrow` |

Every item stores its role under `ITEM_ROLE_KEY`, and its role also sets how it stacks. `ItemRole` is listed bottom to top, and an item's Z value is its role's position in the list. Pieces draw over the selection and the target dots, arrows draw over the pieces, and a selection covers the label on its square. Reordering `ItemRole` changes the stacking.

```{literalinclude} ../../src/ui/board/board_graphics_view.cpp
:language: cpp
:start-after: "[docs: stack-by-role]"
:end-before: "[/docs: stack-by-role]"
:dedent:
```

`squareOrigin(square)` is the only hand-written mapping between squares and the scene. It gives the top-left corner of a square in the scene, for the current orientation. The top-left square is a8 with White at the bottom and h1 when the board is flipped. `flip()` turns the orientation over, moves the 64 squares, recreates the labels and redraws the rest.

A click needs no second mapping. The view maps the cursor into the scene and looks for the square item under it. Each square item stores its square's id under `SQUARE_ID_KEY`.

```{image} chessboard/BoardCoordinates.svg
:alt: For drawing, a chess square maps to a scene position, which the view transform scales to the viewport. For hit-testing, the view maps a mouse position to the scene and reads the square item's stored ID. Resize changes the view transform. Flip changes where squares are placed in the scene.
:class: only-light
```

```{image} chessboard/BoardCoordinates-dark.svg
:alt: For drawing, a chess square maps to a scene position, which the view transform scales to the viewport. For hit-testing, the view maps a mouse position to the scene and reads the square item's stored ID. Resize changes the view transform. Flip changes where squares are placed in the scene.
:class: only-dark
```

```{literalinclude} ../../src/ui/board/board_graphics_view.cpp
:language: cpp
:start-after: "[docs: find-clicked-square]"
:end-before: "[/docs: find-clicked-square]"
:dedent:
```

Pieces are `QGraphicsSvgItem`s. The view loads one `QSvgRenderer` per piece type when it is built, and every item of that type shares it. Each item is scaled to the width of a square. An arrow is a `QGraphicsPathItem`: a filled shape whose shaft starts at the centre of its first square and whose tip rests on the centre of its second.

On every `changed`, the view deletes the selection, target, piece and arrow items and creates them again from the view model. It doesn't update them in place, because there are never more than 32 pieces and a few markers.

## How the board fits its space

The board works with three sizes:

- **The scene.** A square is `SQUARE_SCENE_SIZE` (100) scene units wide, and the scene is `BOARD_SCENE_SIZE`, eight squares by eight. These sizes set the drawing's coordinates, not its size on screen.
- **The preferred size.** `sizeHint()` asks for `DEFAULT_SIZE`, 400 × 400 pixels. Without it, `QGraphicsView` would ask for the scene's whole size.
- **The size on screen.** On every resize, the view scales the scene evenly so the board fills the shorter side of the viewport.

```{literalinclude} ../../src/ui/board/board_graphics_view.cpp
:language: cpp
:start-after: "[docs: scale-to-viewport]"
:end-before: "[/docs: scale-to-viewport]"
:dedent:
```

The view has no scroll bars or frame. On its own it can take any shape, which would leave space beside or below the board. `BoardComponent` places it in a `SquareLayout`, in `src/ui/common/layouts/`, which gives its one widget the largest square that fits and centres it, leaving the rest of the cell to the component. The view is therefore always square, and the board fills it without a margin. `SquareLayout` lives in `common/` because nothing in it is specific to the board.

## How the board looks

`BoardStyle`, in `src/ui/board/board_style.h`, holds every choice about how the board looks. It is a plain struct, and its default member values are the standard look:

- The colours of the squares, the selection, the target dots and drawn arrows.
- The colours of the labels. By default each label takes the other square's colour, so it shows on its square.
- The target dot's radius and the arrow's shaft width, head width and head length. Their names end in `InSquares`, because they are fractions of a square's width.
- The labels' font, weight, size and padding. Names containing `Scene` are in scene units, so the labels shrink with the board.
- The piece set's resource folder. `pieceResource(type)` builds each piece's file name from it, such as `:/chess/w_pawn.svg`.
- `arrowColour(kind)`, which gives each `ArrowKind` its colour.

The view holds a default-constructed style, and nothing sets another one yet. To change the board's look, change the defaults.

## How the domain board handles moves and FEN

`domain::Board`, in `src/domain/chess/board.h`, keeps a chess-library `chess::Board` as a private member instead of inheriting from it, so the library's names never clash with its own.

- **Playing a move.** Each public `playMove` overload ends in a private one that plays a library move. If the FEN changed, it pushes the move onto the move stack and works out the legal moves again. The board relies on callers to supply a valid move.
- **Legal moves.** The board keeps a map from each square to the squares its piece can move to. It rebuilds the map after a successful move, undo or FEN load. `legalTargetsFrom` reads it.
- **Undoing a move.** `undoLastMove` pops the stack and undoes the library's own move object. The stack holds library moves rather than UCI strings because the library undoes a move only with the move that played it.
- **Loading a FEN.** On success, `setFen` replaces the position, clears the move stack and rebuilds the legal targets. A rejected load can partially change the library board and clear its undo history. The domain board restores a saved copy on rejection, preserving the previous position, legal targets and ability to undo.

```{literalinclude} ../../src/domain/chess/board.cpp
:language: cpp
:start-after: "[docs: load-fen]"
:end-before: "[/docs: load-fen]"
:dedent:
```

`src/domain/chess/primitives.h` names the board's dimensions: `FILE_COUNT`, `RANK_COUNT` and `SQUARE_COUNT`. The view uses them for the scene's size, and `SQUARE_COUNT` is also the id of the null square.

## What the tests verify

The tests cover move and FEN handling, selection and arrow notifications, and the view's layout, hit-testing and style. Tests of the use case and view model use a real `Session`. The widget tests run offscreen.

From the repository root, build and run the board's tests.

```powershell
cmake --build --preset debug
ctest --preset debug -R '^test_(board|play_on_board|board_viewmodel|board_graphics_view|board_style|square_layout)$'
```

(arrow-clearing-test)=
### Arrow clearing before position notification

`moveClearsArrows` reads the arrows inside the `positionChanged` handler and checks that the list is already empty. It also checks that the move emits `arrowsChanged` once.

```{literalinclude} ../../tests/unit/app/test_play_on_board.cpp
:language: cpp
:start-after: "[docs: test-move-clears-arrows]"
:end-before: "[/docs: test-move-clears-arrows]"
:dedent:
```

### Test indexes

<details>
<summary>Domain board</summary>

`tests/unit/domain/test_board.cpp` tests `domain::Board`.

| Functionality tested | Test case |
| --- | --- |
| The starting position has 32 pieces. | `startingPositionHas32Pieces` |
| The pawn on e2 can move to e3 and e4. | `legalTargetsFromE2` |
| A piece of the side not to move has no targets. | `noTargetsForOpponentPiece` |
| Playing a move and undoing it restores the FEN. | `playAndUndoRestoresPosition` |
| Loading a FEN sets the position and its legal moves, and empties the move stack. | `setFenLoadsPosition` |
| A FEN that the library rejects leaves the position, move stack and legal moves unchanged, and the earlier move can still be undone. | `setFenFailureKeepsPosition` |

</details>

<details>
<summary>PlayOnBoard use case</summary>

`tests/unit/app/test_play_on_board.cpp` tests `PlayOnBoard` on a real `Session`.

| Functionality tested | Test case |
| --- | --- |
| The starting position has 32 pieces. | `piecesAtStart` |
| The knight on g1 can move to f3 and h3. | `legalTargetsAtStart` |
| A legal move is played and emits `positionChanged` once. | `playLegalMove` |
| An illegal move is refused and emits nothing. | `rejectIllegalMove` |
| Undo emits `positionChanged`. With nothing left to undo, it returns false and emits nothing. | `undoAfterMove` |
| Drawing an arrow adds it and emits `arrowsChanged` once. | `drawArrowAddsArrow` |
| Drawing the same arrow again is refused and emits nothing. | `drawDuplicateArrowIgnored` |
| An arrow from a square to itself is refused and emits nothing. | `drawSameSquareArrowIgnored` |
| A move clears the arrows before `positionChanged` and emits `arrowsChanged` once. | `moveClearsArrows` |
| A move with no arrows emits no `arrowsChanged`. | `moveWithoutArrowsEmitsNoArrowsChanged` |

</details>

<details>
<summary>Board view model</summary>

`tests/unit/presentation/test_board_viewmodel.cpp` tests the click rules of `BoardViewModel`.

| Functionality tested | Test case |
| --- | --- |
| Clicking a piece that can move selects it with its targets and emits `changed` once. | `clickOwnPieceSelects` |
| Clicking a target plays the move and clears the selection. | `clickTargetPlaysMove` |
| Clicking the selected square deselects it and emits `changed` once. | `clickSelectedDeselects` |
| Clicking another piece that can move selects that piece instead. | `clickOtherOwnPieceReselects` |
| Clicking a square that isn't a target clears the selection and plays nothing. | `clickEmptySquareClears` |
| Clicking a piece of the side not to move selects nothing and emits nothing. | `clickOpponentPieceDoesNotSelect` |
| A drawn arrow is stored as a `Default` arrow and emits `changed` once. | `arrowDrawnIsStored` |
| Undo clears the selection. | `undoClearsSelection` |

</details>

<details>
<summary>Board graphics view</summary>

`tests/unit/ui/test_board_graphics_view.cpp` tests `BoardGraphicsView`, alone and inside `BoardComponent`. The tests work out where a square is with their own formula, so a mistake in `squareOrigin` fails them.

| Functionality tested | Test case |
| --- | --- |
| A left click on the top-left square reports a8. | `leftClickReportsSquare` |
| Flipped, the top-left square is h1, and a click on it reports h1. | `flippedLeftClickReportsSquare` |
| A right-drag from e2 to e4 reports that arrow and no click. | `rightDragReportsArrow` |
| A right click without a drag reports nothing. | `rightClickSameSquareReportsNothing` |
| The starting position shows 32 piece items. | `showsStartingPieces` |
| An arrow item appears once the view model draws an arrow. | `arrowAppearsAfterDraw` |
| `ItemRole` is listed bottom to top. This checks the enum's order, not the stacking of a scene. | `itemRolesListedBottomToTop` |
| Resized to 300 × 500, the view shows no scroll bars and the board fits and fills its width. | `noScrollbarsAfterResize` |
| The size hint is `DEFAULT_SIZE`, whatever the scene's size. | `sizeHintIgnoresScene` |
| At 400 × 400, the board's corners are the viewport's corners. | `boardFillsViewportWithoutMargin` |
| Inside `BoardComponent`, the view stays square in wide and tall windows, and the component can shrink below the scene's size. | `componentKeepsBoardSquare` |

</details>

<details>
<summary>Board style</summary>

`tests/unit/ui/test_board_style.cpp` tests `BoardStyle`'s defaults.

| Functionality tested | Test case |
| --- | --- |
| Every piece type has an SVG resource. | `everyPieceHasAResource` |
| Piece resources keep their paths, such as `:/chess/w_pawn.svg`. | `pieceResourcesKeepTheirPaths` |
| A `Default` arrow takes the drawn-arrow colour. | `defaultArrowUsesDrawnColour` |
| Each label takes the other square's colour. | `labelsTakeTheOtherSquareColour` |

</details>

<details>
<summary>Square layout</summary>

`tests/unit/ui/test_square_layout.cpp` tests `SquareLayout`.

| Functionality tested | Test case |
| --- | --- |
| In a wide area, the square is centred horizontally. | `wideAreaCentresSquareHorizontally` |
| In a tall area, the square is centred vertically. | `tallAreaCentresSquareVertically` |
| The layout's margins are kept. | `marginsAreKept` |
| The size hint is a square on the item's longer side, plus the margins. | `sizeHintIsSquare` |
| Adding a second widget replaces the first. | `secondItemReplacesFirst` |

</details>
