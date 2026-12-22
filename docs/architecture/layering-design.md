---
type: architecture
---

# Layering design

CSRT's source dependencies point inward toward the chess domain. The app layer coordinates
work across the boundary through its use cases and ports. These boundaries determine where a
new class belongs, what it can depend on and who may change shared state.

## The layers

CSRT has five layers and one entry component.

| Layer | Folder | CMake target | Responsibility |
|---|---|---|---|
| Domain | `src/domain/` | `csrt_domain` | Chess rules and values, including boards, moves, position identity, statistics and repertoire graphs. Plain C++ with no I/O. |
| App | `src/app/` | `csrt_app` | Use cases, shared working state and interfaces for crossing the app boundary. |
| Data | `src/data/` | `csrt_data` | Network and file I/O, including adapters for Lichess Opening Explorer and repertoire files. |
| Presentation | `src/presentation/` | `csrt_presentation` | View models and item models that translate between app state and the UI. |
| UI | `src/ui/` | `csrt_ui` | The main window, widgets and delegates that display state and pass on player actions. |
| Main | `src/main/` | `csrt_root`, linked by the `csrt` executable | The composition root constructs the object graph. The executable handles process entry. |

## Dependency rules

Each arrow in the diagram points to a direct layer dependency.
[ADR-0001](../adr/0001-organise-csrt-into-layers-whose-dependencies-point-inward.md)

```mermaid
flowchart BT
    app[app] --> domain[domain]
    data[data] --> app
    presentation[presentation] --> app
    ui[ui] --> presentation
    main[main] --> ui
    main --> data
```

A layer may use its dependencies transitively, so domain values can cross layer boundaries.
The domain links `chess_library` privately and keeps its types out of public headers.
[ADR-0007](../adr/0007-keep-the-chess-library-inside-the-domain.md)

Data and presentation are siblings. UI reaches app behaviour through presentation. Only main
depends on data in the application. No layer depends on main. Executables link the
composition-root library.

Presentation reaches app only through use cases, for commands, state reads and subscriptions.
For example, the board and explorer view models receive {cref}`PlayOnBoard` and
{cref}`ExplorePosition` respectively.
[ADR-0005](../adr/0005-reach-the-app-layer-only-through-use-cases.md)

## The composition root

{cref}`CompositionRoot` only constructs the object graph and supplies each object's collaborators.
The member declarations start with the adapter, followed by the app sessions and use cases,
view models and the main window. C++ destroys the members in reverse order, so a dependency
outlives every member that uses it. Qt objects owned as members have no Qt parent.
[ADR-0002](../adr/0002-keep-the-composition-root-free-of-application-behaviour.md)

The executable creates the Qt application and the root, shows the main window and starts the
event loop. Another executable can link `csrt_root` to construct the same graph. Tests assemble
the objects they need for each scenario and can substitute fakes at the ports.
[ADR-0004](../adr/0004-build-the-composition-root-as-a-library-that-executables-link.md)

Keep layout and menu action bindings in UI. Route those actions through presenters to use
cases. App owns the workflows and reacts to shared state changes.

## Where interfaces live

Declare an interface in the inner layer whose needs it expresses. App declares the use cases
that presentation calls and the driven ports it uses to reach data adapters.

| Interface | Declared in | Use |
|---|---|---|
| Use cases and their boundary types | App | Presentation sends commands, reads state and subscribes to changes. |
| {cref}`OpeningExplorer` | App | The explorer session requests statistics. The Lichess adapter implements the port. |
| {cref}`RepertoireRepository` | App | The file adapter loads and saves repertoires for the [File menu](../design/features/repertoire-editor.md#working-copy-and-file-commands). |
| Settings port (planned) | App | A data adapter reads and writes local settings. |
| Chess engine port (planned) | App | A data adapter requests position analysis from an engine. |
| View interfaces, when a presenter uses Passive View | Presentation | UI implements the view. |

Keep ports with the layer that declares them, including when they are split into a separate
build target. App can use domain values and Qt Core types in its interfaces. Network, file and
serialisation code belongs in data.
[Qt usage per layer](#qt-usage-per-layer)

## Where state lives

Every piece of shared state has one owner. That owner accepts changes and announces them.
Other components can keep copies for display or propose changes through the owner's interface.
[ADR-0003](../adr/0003-one-source-of-truth-for-every-piece-of-shared-state.md)

| Kind of state | Meaning | Owner and examples |
|---|---|---|
| Record state | The lasting copy kept between runs. | The repertoire repository handles saved repertoire files in data. Persistence of settings through a settings adapter is planned. |
| Session state | What the player is working on during a run. A working copy holds edits the player can save or discard. | In app, {cref}`Session` owns the board and arrows, {cref}`ExplorerSession` owns fetched statistics and {cref}`SessionRepertoire` owns the [repertoire working copy and its save state](../design/components/session-repertoire.md). |
| Screen state | What a view is currently showing and how it presents it. | Presentation and UI own the selected square, board orientation and scroll position. |

The app layer owns the player's current work. The domain supplies the rules for legal
moves and repertoire lines. Which position the player is studying, which file is open and
whether it has unsaved edits are questions about the app's workflow. The board and explorer
can both follow the position through their own use cases, keeping their presenters independent
of each other. The planned repertoire editor follows the same board position through its
editing use case.

## Qt usage per layer

| Layer | Qt usage |
|---|---|
| Domain | Plain C++, independent of Qt. |
| App | Qt Core only, including public port and use-case headers. |
| Data | Qt Core and Qt Network. |
| Presentation | Qt Core item models and view models. |
| UI | Qt Widgets and SVG support. |

Ports and use cases may use Qt signals for notifications. The project-wide mechanism for
delivering change notifications through use cases is still open.
[ADR-0006](../adr/0006-allow-qt-core-in-the-app-layer.md)

## How app coordinates layers that depend on it

Calls and notifications can cross the same boundary in either direction while source
dependencies point inward. Presentation calls app use cases. App calls data through
app-owned ports. Presentation subscribes to app changes through the use cases it already
depends on.

### The player moves a piece

1. The board widget passes the player's action to its view model, which calls the play-on-board
   use case.
2. The app session changes the board and announces the new position. The explore-position use
   case asks the explorer session for its statistics. Requests for new data go through the
   opening-explorer port to the Lichess adapter.
3. The explore-position use case publishes statistics for the current position. The explorer
   view model updates the table.

See [how statistics reach the table](../design/features/opening-explorer.md#how-statistics-reach-the-table)
for the feature flow, including stored results and outstanding requests.

## How the rules are enforced

Each production target exposes its own layer directory as an include root. CMake's link
dependencies follow the diagram. Link a dependency publicly when the target's public headers
use it, and privately otherwise. Tests are grouped by the layer under test.

Two further checks are planned. An include check compares source includes against each
layer's allowed directories. A CMake interface-header check verifies that domain public
headers compile without Qt include directories.

## Related decisions

Browse all records under [Architecture decisions](architecture-decisions.md#records). Planned
and open entries below describe decisions without a record.

| Decision | Covers | Record |
|---|---|---|
| Organise CSRT into layers whose dependencies point inward | [The layers](#the-layers), [Dependency rules](#dependency-rules) | [ADR-0001](../adr/0001-organise-csrt-into-layers-whose-dependencies-point-inward.md) |
| Limit the composition root to constructing objects and supplying their collaborators | [The composition root](#the-composition-root) | [ADR-0002](../adr/0002-keep-the-composition-root-free-of-application-behaviour.md) |
| The composition root is built as a library that executables link | [The composition root](#the-composition-root) | [ADR-0004](../adr/0004-build-the-composition-root-as-a-library-that-executables-link.md) |
| Interfaces are declared by the layer that uses them | [Where interfaces live](#where-interfaces-live) | Planned |
| The build enforces layer dependencies | [How the rules are enforced](#how-the-rules-are-enforced) | Planned |
| The app layer may use Qt Core, including in port and use-case headers | [Qt usage per layer](#qt-usage-per-layer) | [ADR-0006](../adr/0006-allow-qt-core-in-the-app-layer.md) |
| Which mechanism delivers change notifications through use cases | [Qt usage per layer](#qt-usage-per-layer) | Open |
| One source of truth for every piece of shared state | [Where state lives](#where-state-lives) | [ADR-0003](../adr/0003-one-source-of-truth-for-every-piece-of-shared-state.md) |
| Session state lives in an app-layer session; screen state stays in presentation | [Where state lives](#where-state-lives) | Planned |
| Presentation issues commands, reads app state and subscribes to app changes only through use cases | [Dependency rules](#dependency-rules), [How app coordinates layers that depend on it](#how-app-coordinates-layers-that-depend-on-it) | [ADR-0005](../adr/0005-reach-the-app-layer-only-through-use-cases.md) |
| Keep the chess library inside the domain | [Dependency rules](#dependency-rules) | [ADR-0007](../adr/0007-keep-the-chess-library-inside-the-domain.md) |

## References

- Robert C. Martin, *Clean Architecture*, on dependency direction and crossing boundaries.
- Alistair Cockburn, *Hexagonal Architecture*, on driving and driven ports.
- Martin Fowler, *Patterns of Enterprise Application Architecture*, on Separated Interface,
  and *GUI Architectures*, on record, session and screen state.
