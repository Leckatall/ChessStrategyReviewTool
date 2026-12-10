---
type: architecture
---

# Architecture conformance roadmap

This checklist tracks CSRT’s migration to the [layered architecture](layering-design.md).

## Migration checklist

- ☑ **Tag known architecture violations.** The code and build review marked identified violations with `DEPRECATED` in `c8fdbe0`.
- ☑ **Restore the test baseline.** Commit `1a5851a` repaired the suite. The build and all six then-registered CTest tests passed on 3 December 2026.
- ☑ **Build and test the first driven port using the opening explorer.** The app layer declares the `OpeningExplorer` port, which the data layer's `LichessExplorerService` implements. `ExplorePosition` requests opening statistics through this port. `test_explore_position` verifies the use case with a fake explorer, without widgets or network access.
- ☑ **Build the first use-case port for presentation.** `ExplorerViewModel` reaches the app layer only through `ExplorePosition`, which follows the session's position, requests its statistics, publishes the results and plays the moves chosen from them. See [Opening Explorer](../design/features/opening-explorer.md).
- ☑ **Migrate presentation and data to app-owned ports.** The board and explorer view models reach app through use cases under [ADR-0005](../adr/0005-reach-the-app-layer-only-through-use-cases.md). The Lichess adapter implements the app-owned opening explorer port. The app session owns shared state and announces changes. Presentation and data have no direct dependency.
- ☑ **Resolve the remaining tagged violations.** The last one, the `loadEnv` helper declared outside the `csrt::data` namespace, was moved into it on 8 December 2026. No `DEPRECATED` tag remains, and the test suite passes.
- ☐ **Begin regular feature development.** Use the working ports and their tests as examples when adding features.

## Open design decisions

- Choose a common mechanism for delivering use-case change notifications to presentation. Qt signals are an option under [ADR-0006](../adr/0006-allow-qt-core-in-the-app-layer.md).
