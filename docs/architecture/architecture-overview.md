---
type: architecture
---

# Architecture overview

ChessStrategyReviewTool (CSRT) puts chess rules and application workflows at the centre of a
hexagonal architecture. The desktop interface drives those workflows, and the core reaches
external services through ports it owns.

## System overview

Players use the desktop interface to play through positions and see move statistics from
Lichess Opening Explorer. The arrows show runtime interactions. The desktop app includes
the interface, application core and data adapters. The adapters connect it to Lichess and
the local filesystem.

Players can create, open, copy and close local repertoire files from the File menu.
Settings storage is the only planned part shown in the diagram.

```{diagram}
:alt: The desktop interface invokes use cases that apply chess rules and reach adapters through app ports. Adapters fetch Lichess statistics and handle repertoire files. Settings storage is planned.
:unnumbered:

group "Runtime" across @layout {
    group "Player interaction" down @layout {
        player = component "Chess player" "Studies openings and manages repertoire files." "Person" @external
        interface = component "Desktop interface" "Board, opening statistics and file commands." "Desktop app · Qt Widgets and presentation models" @presentation_box
        usecases = component "Use cases and session" "Run workflows and own the working state." "Application core · C++ and Qt Core" @app_box
        domain = component "Chess domain" "Rules for positions, moves and repertoire lines." "Application core · C++" @domain_box
    }
    group "Data access" down @layout {
        lichess = component "Lichess" "Opening Explorer API" "External system" @external
        adapters = component "Data adapters" "Handle network and file operations." "Desktop app · C++ and Qt" @data_box
        files = component "Local filesystem" "Saved repertoires and user settings." "Local storage" @external
    }
}

player -> interface "Explores and manages files"
interface -> usecases "Invokes use cases"
usecases -> domain "Uses rules"
usecases -> adapters "Uses app ports"
adapters -> lichess "Fetch stats over HTTPS"
adapters -> files "Read and write"
```

## The hexagon

The domain supplies chess rules and values, and the app layer coordinates use cases and owns
the working state. UI and presentation adapt player actions and app state to the desktop
interface. Data adapters handle network and file I/O. Source dependencies point inward, so the
app can be tested with fakes in place of the data adapters.
[Layering design](layering-design.md#the-layers) ·
[ADR-0001](../adr/0001-organise-csrt-into-layers-whose-dependencies-point-inward.md)

The arrows below show source dependencies. The settings port in the diagram is planned.

```{diagram}
:alt: The UI depends on presentation, which calls the use cases. Use cases read and change session state. Both the use cases and the session depend on the domain. Data adapters implement app-owned ports.
:unnumbered:

widgets = component "UI" "Qt widgets" "Driving adapter" @ui_box
presentation = component "Presentation" "View and item models" "Driving adapter" @presentation_box
layer "Application core" @app {
    usecases = component "Use cases" "Commands, reads and notifications" "Driving ports"
    session = component "Session" "Owns working state" "App layer"
    domain = component "Domain" "Chess and repertoire rules" @domain_box
    ports = component "Driven ports" "Explorer, storage, settings" "App layer"
}
data = component "Data adapters" "Network and file I/O" "Driven adapters" @data_box

widgets -> presentation "Uses view models"
presentation -> usecases "Calls use cases"
usecases -> session "Reads and changes state"
usecases -> domain "Applies rules"
session -> domain "Holds the board"
data -> ports "Implements"
```

## Ports and state

Presentation uses app-owned use cases to send commands, read state and subscribe to changes.
The app owns the current board position, explorer results and
[repertoire working copy](../design/components/session-repertoire.md).
[Where state lives](layering-design.md#where-state-lives) ·
[ADR-0005](../adr/0005-reach-the-app-layer-only-through-use-cases.md)

| Driven port | Purpose and adapter |
|---|---|
| Opening explorer | Fetches move statistics for a position through the Lichess adapter. |
| Repertoire repository | The file use case loads repertoires and the working copy's owner writes them through the same local file adapter. |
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
- [Repertoire editor](../design/features/repertoire-editor.md) covers file commands and the planned editing workflow.
- [Architecture decisions](architecture-decisions.md) records the choices behind the layer boundaries.
- [Composing widgets](../conventions/composing-widgets.md) gives the conventions for assembling the desktop interface.

```{toctree}
:hidden:

layering-design
ADRs <architecture-decisions>
```
