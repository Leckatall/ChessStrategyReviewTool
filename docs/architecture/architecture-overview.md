---
type: architecture
---

# Architecture overview

ChessStrategyReviewTool (CSRT) puts chess rules and application workflows at the centre of a
hexagonal architecture. The desktop interface drives those workflows, and the core reaches
external services through ports it owns.

## System overview

Players use the desktop interface to play through positions and see move statistics from
Lichess Opening Explorer. The diagram's arrows show runtime interactions. It also shows the
planned repertoire editor and local storage for repertoires and settings. The file adapter
already reads and writes repertoire files. Connecting it to the desktop app is planned.

```{image} architecture-overview/ArchitectureOverview.svg
:alt: The player uses the desktop interface. Use cases apply chess rules and call the Lichess adapter through an app-owned port. The diagram also shows planned repertoire editing and local storage.
:class: only-light
```

```{image} architecture-overview/ArchitectureOverview-dark.svg
:alt: The player uses the desktop interface. Use cases apply chess rules and call the Lichess adapter through an app-owned port. The diagram also shows planned repertoire editing and local storage.
:class: only-dark
```

## The hexagon

The domain supplies chess rules and values, and the app layer coordinates use cases and owns
the working state. UI and presentation adapt player actions and app state to the desktop
interface. Data adapters handle network and file I/O. Source dependencies point inward, so the
app can be tested with fakes in place of the data adapters.
[Layering design](layering-design.md#the-layers) ·
[ADR-0001](../adr/0001-organise-csrt-into-layers-whose-dependencies-point-inward.md)

The arrows below show source dependencies. The settings port in the diagram is planned.

```{image} architecture-overview/ArchitectureLayers.svg
:alt: The UI depends on presentation, which reaches app through use cases. Data adapters depend on app-owned ports. The domain supplies chess and repertoire rules.
:class: only-light
```

```{image} architecture-overview/ArchitectureLayers-dark.svg
:alt: The UI depends on presentation, which reaches app through use cases. Data adapters depend on app-owned ports. The domain supplies chess and repertoire rules.
:class: only-dark
```

[Structurizr DSL for both views](architecture-overview/workspace.dsl)

## Ports and state

Presentation uses app-owned use cases to send commands, read state and subscribe to changes.
The app owns the current board position and the explorer results.
[Where state lives](layering-design.md#where-state-lives) ·
[ADR-0005](../adr/0005-reach-the-app-layer-only-through-use-cases.md)

| Driven port | Purpose and adapter |
|---|---|
| Opening explorer | Fetches move statistics for a position through the Lichess adapter. |
| Repertoire repository | Loads and saves a repertoire through a local file adapter. The editor workflow that uses it is planned. |
| Settings (planned) | Reads and writes user preferences and credentials through a local settings adapter. |
| Chess engine (planned) | Evaluates positions and finds candidate moves through a UCI engine adapter. |

The composition root supplies concrete adapters and connects the layers at startup.
[The composition root](layering-design.md#the-composition-root)

## How a request flows

A move on the board enters the app through a use case. The new position triggers an explorer
update, and statistics return to presentation through a use case.
[How app coordinates layers that depend on it](layering-design.md#how-app-coordinates-layers-that-depend-on-it)

## Further reading

- [Opening Explorer](../design/features/opening-explorer.md) follows statistics from the current position to the table.
- [Repertoire editor](../design/features/repertoire-editor.md) covers the planned editing workflow and the repository it uses.
- [Architecture decisions](architecture-decisions.md) records the choices behind the layer boundaries.
- [Composing widgets](../conventions/composing-widgets.md) gives the conventions for assembling the desktop interface.

```{toctree}
:hidden:

layering-design
ADRs <architecture-decisions>
```
