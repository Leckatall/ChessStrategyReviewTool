# Architecture conformance roadmap
<show-structure depth="2"/>

This checklist tracks CSRT’s migration to the [layered architecture](layering-design.md).

## Migration checklist {id="migration-checklist"}

- ☑ **Tag known architecture violations.** The code and build review marked identified violations with `DEPRECATED` in `c8fdbe0`.
- ☑ **Restore the test baseline.** Commit `1a5851a` repaired the suite. The build and all six registered CTest tests passed on 3 December 2026. The repertoire creation test case remains disabled because the service can write an unnamed `.rep` file.
- ☐ **Build and test the first driven port using the opening explorer.** Have app request opening statistics through a port it owns, with a data-layer adapter implementing it. Verify the behaviour in app-layer tests with a fake explorer, without widgets or network access.
- ☐ **Build the first use-case port for presentation.** Expose the commands, state reads and change notifications a presenter needs for one workflow, such as playing a move. Verify that the presenter uses the port in a working desktop workflow.
- ☐ **Migrate presentation and data to app-owned ports.** Route all presentation commands, state reads and change subscriptions through use cases under [ADR-0005](0005-reach-the-app-layer-only-through-use-cases.md). Route data adapters’ interactions with app through app-owned driven ports. Keep state ownership and change announcements in the app session. Remove all direct communication and build dependencies between presentation and data.
- ☐ **Resolve the remaining tagged violations.** Fix or remove the non-conforming code and build dependencies, remove each architecture-related `DEPRECATED` tag once its violation is resolved, and verify that the test suite still passes.
- ☐ **Begin regular feature development.** Use the working ports and their tests as examples when adding features.

{type="none"}

## Open design decisions {id="open-design-decisions"}

- Decide how much Qt the app layer can use.
- Choose how use cases deliver change notifications.

Both decisions are tracked in the [layering design](layering-design.md#qt-usage-per-layer).
