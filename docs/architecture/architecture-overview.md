# Architecture overview

This topic gives the broad shape of ChessStrategyReviewTool (CSRT): a hexagonal architecture, also known as ports and adapters. It is written for anyone who wants the big picture before reading the detail in [Layering design](layering-design.md).

:::{note}
**Status: future implementation.** This document outlines the intended architecture, not the code as it stands today. It will be updated once that architecture has been implemented.

:::

## System overview

```{image} architecture-overview/ArchitectureOverview.svg
:alt: The player uses the desktop interface to reach the application core. The core applies chess and repertoire rules and calls data adapters through app-owned ports. The adapters connect to Lichess Opening Explorer and local files.
:class: only-light
```

```{image} architecture-overview/ArchitectureOverview-dark.svg
:alt: The player uses the desktop interface to reach the application core. The core applies chess and repertoire rules and calls data adapters through app-owned ports. The adapters connect to Lichess Opening Explorer and local files.
:class: only-dark
```

The arrows show interactions at runtime. The desktop interface invokes use cases, and those use cases request opening statistics or storage through app-owned ports.

## Why a hexagonal architecture

CSRT's core is chess and repertoire logic. Everything around it is a detail that may change: where move statistics come from, how repertoires are stored, which engine analyses a position, and how the whole thing is shown on screen. A hexagonal architecture keeps those details at the edge, so that:

- **The core can be tested on its own,** with fakes in place of the network, the file system and the widgets.
- **External sources can be swapped or added.** The Lichess opening explorer, the repertoire storage format and a future chess engine each sit behind an interface that the core owns.
- **The user interface can change without touching the core.** Widgets, dialogs and layouts are adapters, like any other.

## The hexagon

```{image} architecture-overview/ArchitectureLayers.svg
:alt: Concentric layers place the chess domain at the center, the app layer around it, and adapters at the edge. UI depends on presentation. Presentation reaches the session only through use cases. Data adapters implement driven ports owned by the app.
:class: only-light
```

```{image} architecture-overview/ArchitectureLayers-dark.svg
:alt: Concentric layers place the chess domain at the center, the app layer around it, and adapters at the edge. UI depends on presentation. Presentation reaches the session only through use cases. Data adapters implement driven ports owned by the app.
:class: only-dark
```

The arrows point inward along source-code dependencies. Presentation enters the app layer through use cases for commands, state reads and change subscriptions. The session stays inside the app layer and owns the working state. On the other side, data adapters depend on the app-owned ports they implement. [ADR-0005](../adr/0005-reach-the-app-layer-only-through-use-cases.md) · [Layering design](layering-design.md#dependency-rules)

[Structurizr DSL for both views](architecture-overview/workspace.dsl)

## The core

The core has two parts.

The domain
: Chess concepts and rules: boards, moves, FEN, the position graph, repertoire data and move statistics. It is plain C++ and knows nothing about the application around it.

The application
: Everything CSRT does with those concepts. It holds the use cases (exploring a position, editing a repertoire, managing the repertoire library), the session that owns what the user is working on, and the ports through which the outside world reaches the core and the core reaches the outside world.

Adapters handle network access, file access and the user interface. The app layer may use Qt Core, including signals in ports and use cases. [ADR-0006](../adr/0006-allow-qt-core-in-the-app-layer.md)

## Ports

A port is an interface that the core declares, describing a conversation with the outside world in the core's own terms.

### Driving ports

Presentation reaches the app layer exclusively through use-case ports. Each presenter receives interfaces that expose the commands, state reads and change notifications it needs. The session owns its state and announces changes within the app layer. [ADR-0005](../adr/0005-reach-the-app-layer-only-through-use-cases.md)

| Port | Purpose |
|---|---|
| Use cases | One interface per user task, such as exploring the current position or editing the open repertoire. Requests and results use plain types. |

### Driven ports

Driven ports are how the core asks the outside world for something. The core calls them, and driven adapters implement them.

| Port | Purpose |
|---|---|
| Opening explorer | Move statistics for a position. |
| Repertoire repository | Load, save and list repertoires. |
| Settings | Read and write user preferences and credentials. |
| Chess engine (planned) | Evaluate positions and find the best moves, for finding tricky lines and checking whether moves are sound. |

## Adapters

An adapter translates between a port and a particular technology.

| Adapter | Side | Port | Technology |
|---|---|---|---|
| Presentation and UI | Driving | Use cases | Qt view models, item models and widgets |
| Lichess explorer client | Driven | Opening explorer | HTTP requests to the Lichess opening explorer API |
| Repertoire storage | Driven | Repertoire repository | JSON files on disk |
| Settings store | Driven | Settings | Local configuration files |
| Engine client (planned) | Driven | Chess engine | A UCI engine run as a separate process |
| Test fakes | Driven | Any driven port | In-memory stand-ins |

Adapters never talk to each other. The UI never calls the Lichess client, and the repertoire storage never updates a view. Any interaction between them goes through the core.

## Configuration

Something has to decide which adapter goes with which port. In CSRT that is the composition root in `src/main/`. It creates the driven adapters, passes them to the core, creates the driving adapters on top of the core and shows the main window. It contains no other behaviour.

Tests do the same job on a smaller scale: each builds just the core objects it needs and plugs in fakes.

The composition root is described in [The composition root](layering-design.md#the-composition-root).

## How a request flows

When the user plays a move on the board:

1. The UI reports the move, and the board view model calls the play-move use case.
2. The use case asks the session to play the move. The session updates the current position and announces the change.
3. The explore-position use case receives the notification and reads the new position.
4. If the FEN differs from the latest request, the use case requests statistics through the opening-explorer port. The Lichess client implements the port at runtime.
5. The result comes back through the port. The use case publishes it, and the explorer view model updates the table.

The core drives the whole workflow without naming a single adapter. The same flow, with the direction of each dependency, is worked through in [How app coordinates layers that depend on it](layering-design.md#how-app-coordinates-layers-that-depend-on-it).

## How the hexagon maps onto the code

CSRT implements the hexagon as layers, each a static library.

| Hexagon role | Layer | Folder | CMake target |
|---|---|---|---|
| Core: domain | Domain | `src/domain/` | `csrt_domain` |
| Core: application and ports | App | `src/app/` | `csrt_app` |
| Driven adapters | Data | `src/data/` | `csrt_data` |
| Driving adapters | Presentation | `src/presentation/` | `csrt_presentation` |
| Driving adapters | UI | `src/ui/` | `csrt_ui` |
| Configuration | Main | `src/main/` | `csrt_root`, linked by the `csrt` executable |

[Layering design](layering-design.md) gives the detail: the exact dependency rules, where each interface is declared, which component owns each kind of state, and how the rules are enforced.

## Rules the architecture relies on

| Rule | Decided in |
|---|---|
| Every dependency points into the core. The core never depends on an adapter. | [ADR-0001](../adr/0001-organise-csrt-into-layers-whose-dependencies-point-inward.md) |
| Driving and driven adapters never depend on each other. | [ADR-0001](../adr/0001-organise-csrt-into-layers-whose-dependencies-point-inward.md) |
| Ports are declared by the core, not by the adapters that implement them. | Planned (see [Where interfaces live](layering-design.md#where-interfaces-live)) |
| Presentation accesses the app layer only through use cases, including commands, state reads and change subscriptions. | [ADR-0005](../adr/0005-reach-the-app-layer-only-through-use-cases.md) |
| Qt Core is the only Qt module the app layer may use, including in public port and use-case headers. | [ADR-0006](../adr/0006-allow-qt-core-in-the-app-layer.md) |
| Every piece of shared state has one owner, and only that owner changes it. | [ADR-0003](../adr/0003-one-source-of-truth-for-every-piece-of-shared-state.md) |
| The composition root only constructs and connects objects. | [ADR-0002](../adr/0002-keep-the-composition-root-free-of-application-behaviour.md) |
| The composition root is a library, so other executables can reuse it. | [ADR-0004](../adr/0004-build-the-composition-root-as-a-library-that-executables-link.md) |

## Further reading

- [Layering design](layering-design.md): the detailed design of the layers that implement the hexagon.
- [Composing widgets](../conventions/composing-widgets.md) describes how to give widgets clear roles, group them and connect them.
- [Software design](../design/software-design.md) explains how individual parts of CSRT work or are intended to work, such as how the Opening Explorer gets its statistics.
- [Architecture conformance roadmap](architecture-conformance-roadmap.md): a checklist that tracks the code's migration to the layered architecture.
- [Architecture decisions](architecture-decisions.md): the decisions behind this design, recorded as ADRs, starting with [ADR-0001](../adr/0001-organise-csrt-into-layers-whose-dependencies-point-inward.md).
- Alistair Cockburn, "Hexagonal Architecture" (alistair.cockburn.us): the original description of ports and adapters.

```{toctree}
:hidden:

layering-design
architecture-conformance-roadmap
ADRs <architecture-decisions>
```
