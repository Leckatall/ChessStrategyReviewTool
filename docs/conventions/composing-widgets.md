---
type: convention
---

# Composing widgets

Give each widget in the UI layer a clear role and let its host arrange it and connect its signals.

Put new code in a folder for its feature, such as `src/ui/board/`, or in
`src/ui/common/` if several features share it.

## One widget, one role

Give each widget one role. A view presents one part of the interface and handles input for
it. A host assembles child widgets into one part of the interface. Creating those children,
laying them out and connecting their signals are all part of the host's role.

Split a widget when its responsibilities can change independently. Changing how the
chessboard handles square clicks should be local to the board view. Moving the Flip and
Undo buttons should be local to the widget that arranges them.

The board illustrates this split. `BoardGraphicsView` is a `QGraphicsView` that
displays the board and emits `squareClicked` and `arrowDrawn`. `BoardComponent` creates
the view and the controls, arranges them, and connects their signals to the board view
model.

## Components

A **component** is a plain `QWidget` subclass whose role is to host child widgets. Group
children into a component when they form a unit that the parent lays out as a whole.
`MainWindow` places the board and explorer side by side without needing to know
the layout inside each one.

Use the `Component` suffix for that kind of host, as `BoardComponent` does. A subclass of
a specialised Qt widget keeps a name that reflects its Qt role. `BoardGraphicsView` is
a `QGraphicsView`, and `MainWindow` is a `QMainWindow` even though it also hosts widgets.

## How widgets communicate

The host supplies children with the models and settings they need and listens for the
signals they emit. A child reports an interaction through a signal. The host can connect
that signal directly to the view model that handles it, as `BoardComponent` does with
`squareClicked`. Keep a child independent of the parent and sibling classes that use it.

For state shared across features, wire each view to the presentation interface for the
state it needs. The board and opening explorer both react to changes to the current
position through their view models. The shared state has one owner under
[ADR-0003](../adr/0003-one-source-of-truth-for-every-piece-of-shared-state.md), and
presentation reaches the app layer through the use cases specified by
[ADR-0005](../adr/0005-reach-the-app-layer-only-through-use-cases.md).

## How it is checked

Clang-tidy checks general identifier casing. Review covers the `Component` suffix and the
composition rules.

| Check | Fails on | Where |
| --- | --- | --- |
| Code review | Misplaced widgets, mixed view and host roles, names that misstate a widget's role, or wiring that bypasses the presentation interface or couples a child to its parent or siblings | Review of changes in `src/ui/` |
