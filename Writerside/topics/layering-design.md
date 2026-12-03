# Layering design

<show-structure depth="2"/>

This topic describes how ChessStrategyReviewTool (CSRT) is divided into layers, which way dependencies point, where interfaces and state live, and how the layers work together at runtime. It is written for anyone deciding where a piece of code belongs.

> **Status: partly decided.** This topic describes the target design. See [](#today-vs-design) for the work that remains and [](#related-decisions) for accepted decisions, planned decisions and open questions.
{style="note"}

## The layers {id="the-layers"}

CSRT has five layers and one entry component.

| Layer | Folder | CMake target | Responsibility |
|---|---|---|---|
| Domain | `src/domain/` | `csrt_domain` | Chess concepts and rules: positions, moves, FEN, the position graph, repertoire data, statistics. Plain C++ with no I/O. |
| App | `src/app/` | `csrt_app` | The application layer: use cases, the ports the application needs, the data that crosses its boundary, and the session. It coordinates the other layers but contains no business rules and no I/O mechanics. |
| Data | `src/data/` | `csrt_data` | Adapters that implement the app's ports: the Lichess explorer client, the repertoire repository on disk, settings. All network, file and format code lives here. |
| Presentation | `src/presentation/` | `csrt_presentation` | Presenters or view models and the Qt item models. Turns application state into something a view can show, and turns user intent into application calls. |
| UI | `src/ui/` | `csrt_ui` | Widgets, delegates, dialogs and the main window. Displays presentation state and emits user intent. |
| Main | `src/main/` | `csrt_root` (static library), linked by the `csrt` executable | The composition root: construction of the object graph, plus the process setup that every executable built on it shares. `main.cpp` is compiled only into the `csrt` executable. |

"App" means the application layer only. It is not the executable and does not contain the composition root.

## Dependency rules {id="dependency-rules"}

The layers and dependency directions are decided in [ADR-0001](0001-organise-csrt-into-layers-whose-dependencies-point-inward.md). [ADR-0005](0005-reach-the-app-layer-only-through-use-cases.md) defines how presentation accesses app.

```mermaid
flowchart BT
    app[app] --> domain[domain]
    data[data] --> app
    presentation[presentation] --> app
    ui[ui] --> presentation
    main[main] --> ui
    main --> data
```

An arrow means "depends on": the layer at the tail may include headers from, and link against, the layer at the head. A layer may also use anything its dependencies depend on, so every layer can use domain types.

1. **Dependencies point inward, towards the domain.** No layer depends on a layer further out.
2. **Data and presentation are siblings.** Neither may depend on the other. Presentation never sees the Lichess client or the repository, and data never sees a presenter.
3. **UI depends only on presentation.** It reaches application behaviour through its presenters, never directly.
4. **Only main depends on data.** Main constructs the data-layer adapters and hands them to the app layer through its ports.
5. **No layer depends on main.** Main is built as the `csrt_root` library, which only executables link: `csrt`, and tools in this repository such as a screenshot tool.
6. **Presentation reaches app only through use cases.** This covers commands, reads of session state, and subscriptions to change notifications. Each presenter receives use-case interfaces that expose the app capabilities it needs.

## What the app layer contains {id="what-the-app-layer-contains"}

The app layer is the hub of the design, and the layer most often misunderstood, so its contents are listed in full.

It contains:

- **Use cases.** Each coordinates domain objects to carry out one user task, such as exploring the current position, editing the open repertoire, or managing the repertoire library. Business rules stay in the domain; use cases only orchestrate.
- **Driving ports.** These are the use-case interfaces that presentation uses to issue commands, read state and subscribe to changes.
- **Driven ports.** These are the interfaces the application needs from outside, such as an opening explorer, a repertoire repository and settings. The app layer declares them and the data layer implements them.
- **Boundary data.** Each use case owns its own request and result types. They are plain and free of framework types. Domain value types can cross boundaries directly, because every layer depends on the domain.
- **The session** (see [](#where-state-lives)).

It does not contain:

- the composition root (that is main);
- widgets or Qt item models (presentation and UI);
- network, file or serialisation code (data);
- chess rules (domain).

## Where interfaces live {id="where-interfaces-live"}

**An interface lives with the more stable, inner layer, which is normally the layer that uses it.** This is Fowler's *Separated Interface* pattern, and it follows from dependency inversion and Martin's stable-dependencies principle.

| Interface | Declared in | Implemented or used by |
|---|---|---|
| Use-case interfaces and their request and result types | App | Used by presentation for commands, state reads and change subscriptions |
| Opening explorer, repertoire repository, settings (driven ports) | App | Implemented by data |
| View interfaces, if presenters use Passive View | Presentation | Implemented by widgets in UI |
| Domain value types | Domain | Used by every layer |

Two placements to avoid:

- **Ports declared in the data layer.** The app layer would then depend on data, and nothing would be inverted.
- **A shared "contracts" package outside the layering**, holding interfaces from several layers. Packages like this tend to grow include cycles between themselves and the layers they serve.

If the app layer's interfaces are ever split into their own target (for example `csrt_app_api`), that target still belongs to the app layer. It holds only ports and boundary types, and depends only on the domain.

## Where state lives {id="where-state-lives"}

Martin Fowler separates three kinds of state in a GUI application. Each has one owner in CSRT.

That every entity and every piece of shared state has exactly one owner, which is its single source of truth, is decided in [ADR-0003](0003-one-source-of-truth-for-every-piece-of-shared-state.md). Other components may hold copies, but only the owner changes the state. Which layer each owner lives in, as set out in the table below, is not yet decided.

| Kind of state | Meaning | Examples in CSRT | Owner |
|---|---|---|---|
| Record state | The lasting copy | Saved repertoires, saved settings | The repository and settings ports, implemented in data |
| Session state | What the user is working on and can save or discard | The open repertoire (as a working copy), the current move line, undo history, whether there are unsaved changes | The session, in app |
| Screen state | What the widgets currently show | The selected square, board orientation, scroll positions, panel layout | Presenters and widgets |

The session belongs in the app layer:
- It isn't domain. It holds domain values, but "which repertoire is open" and "has it been saved" are not chess rules.
- It isn't presentation. The board, explorer and repertoire panels all share it. If one presenter owned it, the others would depend on that presenter.

Qt item models adapt session state without storing a separate copy. The session announces changes to the state it owns. Presentation receives those notifications through use cases, and the models announce the resulting changes so the views repaint.

## How app coordinates layers that depend on it {id="how-app-coordinates"}

Data and presentation both depend on app, yet app runs workflows that involve both. This works because **the direction of a call and the direction of a source-code dependency don't have to match**. App coordinates through interfaces it declares itself, so calls can flow outward while every dependency points inward.

| Interaction | Direction of the call | Direction of the dependency | How |
|---|---|---|---|
| Presentation issues a command or reads state | presentation → app | presentation → app | Presentation calls a use-case interface that exposes the operation. |
| App needs something from outside | app → data | **data → app** | App calls a port it declared. A data-layer adapter implements it. App never names the adapter. |
| App tells presentation that something changed | app → presentation | **presentation → app** | The state owner announces the change, and presentation subscribes through a use-case interface. The notification mechanism is open. |

### Example: the user plays a move on the board

1. The board widget reports the user's move. The board presenter calls the play-move use case, which asks the session to play it (presentation → app).
2. The session updates the current line and announces that the position changed. The explorer presenter receives the notification through the explore-position use case (app → presentation, through observation).
3. The explorer presenter reads the current position and requests its statistics through the explore-position use case (presentation → app).
4. The use case calls the opening-explorer port (app → port). At runtime the port is the Lichess adapter in data, but the use case knows only the interface.
5. The adapter makes the request and delivers the result back through the port. The use case checks that the request is still the current one and publishes the result (app → presentation, through observation).
6. The explorer presenter updates its item model, and the table repaints.

App drives the whole workflow, yet it includes only domain headers and its own interfaces. It can be tested with a fake explorer and a listener that records notifications: no network and no widgets.

## The composition root {id="the-composition-root"}

Main is the **composition root**: the one place where concrete objects are created and connected. Mark Seemann places it "as close as possible to the application's entry point". Robert Martin calls the same role the *Main component*, the lowest-level detail of the system.

The composition root is a component, not a single function. `src/main/` may contain several files. Nothing in a layer includes them, and only executables link the library. It stays small because it has **one job: constructing objects and handing each one the collaborators it needs**.

- **`main.cpp`** does process-level setup only. It creates the Qt application object, sets the organisation and application name (needed before settings or standard paths are used), registers metatypes by calling `registerMetatypes()` from the root library, creates the composition root, shows the main window and runs the event loop.
- **A composition-root class** owns the object graph as data members, declared from the outside of the system inwards:
  1. data-layer adapters;
  2. the session and use cases;
  3. presenters;
  4. the main window.

  Its constructor only passes each object its dependencies. It exposes the main window, so that an executable can show or capture it, and nothing else until a tool needs more.
- **Per-feature groupings**, once the root grows: small structs or factory functions inside `src/main/`, one per feature.

Object lifetime follows from C++ member ordering. Members are built in declaration order and destroyed in reverse, so if they are declared from outermost to innermost, every object outlives everything that refers to it. `QObject`s owned this way should not also be given a Qt parent, or they will be deleted twice.

What stays out of the root:

| Concern | Belongs in |
|---|---|
| Layout, docks, menus, toolbars, status bar | The main window (UI) |
| Reactions between features, such as "the board moved, so the explorer refreshes" | The session announces changes it owns. Presenters subscribe through their use cases and handle the updates. |
| Reading settings, paths and tokens | Data-layer adapters behind the settings port |
| Commands such as New, Open, Save, Undo and Redo | `QAction`s in the main window invoke presenters, which call the corresponding use cases. |

Tests don't reuse the production root. Each test builds the small object graph it needs, using fakes from `tests/support/`.

Tools that need the whole application, such as a screenshot tool, link `csrt_root` and build a `CompositionRoot`.

## Qt usage per layer {id="qt-usage-per-layer"}

> **Open decision.** This choice needs to be made, and recorded as an ADR, before the app layer's interfaces are written.
{style="warning"}

| Layer | Qt allowed |
|---|---|
| Domain | None. The domain is plain C++. |
| App | **Option A:** non-visual Qt only (Qt Core, plus Qt GUI for `QUndoStack`), and port headers stay Qt-free. **Option B:** no Qt; the app layer provides its own notification mechanism and undo history. |
| Data | Qt Core and Qt Network as needed. |
| Presentation | Qt Core and Qt GUI, including item models. No widgets. |
| UI | Qt Widgets. |

Option A is recommended. Qt's undo framework and signals fit the session naturally. The risk this design guards against is not Qt in the app layer; it is the app layer depending on outer layers.

The choice of mechanism for delivering change notifications through use-case interfaces is also open.

## How the rules are enforced {id="how-the-rules-are-enforced"}

A rule that nothing checks drifts, so these rules are meant to be enforced by the build:

- **One include root per target, and no global include path.** A header from a layer that isn't a dependency won't be found.
- **Link dependencies match the diagram.** Targets link `PRIVATE` unless a dependency's types appear in their public headers.
- **The core is verified Qt-free.** The domain (and, under option A, the port headers) declare their headers in a CMake header set with `VERIFY_INTERFACE_HEADER_SETS`, and a test builds the verifier.
- **An include-check test** compares every `#include` against the list of folders each layer may use.
- **Tests are organised by layer.** Each test links only its layer and that layer's dependencies.

## Today's code compared with this design {id="today-vs-design"}

The current code differs from this design in the following ways.

Nonconforming debt under [ADR-0001](0001-organise-csrt-into-layers-whose-dependencies-point-inward.md):

- Presentation links data, so UI can see it too.
- View models depend on the concrete Lichess and persistence classes. The existing explorer interface is unused.
- `RepertoireService`, a use case, lives in data.

Nonconforming debt under [ADR-0003](0003-one-source-of-truth-for-every-piece-of-shared-state.md):

- `RepertoireViewModel` changes the open repertoire through a reference into `RepertoireService`, rather than through its owner.

Nonconforming debt under [ADR-0005](0005-reach-the-app-layer-only-through-use-cases.md):

- `BoardTableViewModel` calls `Session::playMove` directly, and `ExplorerViewModel` subscribes directly to `Session::positionChanged`.

Differences that will become nonconforming debt once the matching ADR is accepted:

- Domain headers include Qt only for `Q_DECLARE_METATYPE`.
- The open repertoire is not owned by the app-layer session, which so far owns only the current position.

## Related decisions {id="related-decisions"}

This design depends on the following decisions. Each is recorded as an `ADRs/NNNN-*.md` topic in this documentation once accepted, following `docs/conventions/architecture-decision-records.md`.

| Decision | Covers | Record |
|---|---|---|
| Organise CSRT into layers whose dependencies point inward | [](#the-layers), [](#dependency-rules) | [ADR-0001](0001-organise-csrt-into-layers-whose-dependencies-point-inward.md) |
| The composition root is built as a library that executables link | [](#the-composition-root) | [ADR-0004](0004-build-the-composition-root-as-a-library-that-executables-link.md) |
| Interfaces are declared by the layer that uses them | [](#where-interfaces-live) | Planned |
| The build enforces layer dependencies | [](#how-the-rules-are-enforced) | Planned |
| Which Qt modules each layer may use | [](#qt-usage-per-layer) | Open |
| Which mechanism delivers change notifications through use cases | [](#qt-usage-per-layer) | Open |
| One source of truth for every piece of shared state | [](#where-state-lives) | [ADR-0003](0003-one-source-of-truth-for-every-piece-of-shared-state.md) |
| Session state lives in an app-layer session; screen state stays in presentation | [](#where-state-lives) | Planned |
| Presentation issues commands, reads app state and subscribes to app changes only through use cases | [](#dependency-rules), [](#how-app-coordinates) | [ADR-0005](0005-reach-the-app-layer-only-through-use-cases.md) |

## References {id="references"}

- Robert C. Martin, *Clean Architecture*: the Dependency Rule, crossing boundaries, ch. 26 "The Main Component".
- Alistair Cockburn, Hexagonal Architecture (ports and adapters): driving and driven ports.
- Martin Fowler, *Patterns of Enterprise Application Architecture*: Separated Interface, Unit of Work.
- Martin Fowler, "GUI Architectures": record, session and screen state.
- Mark Seemann: "Composition Root", "Composition Root location" and "Composition Root reuse" (blog.ploeh.dk).
- Robert C. Martin: the Stable Dependencies and Stable Abstractions principles.
- Qt documentation: Model/View programming, Object Trees & Ownership, the Undo Framework.
