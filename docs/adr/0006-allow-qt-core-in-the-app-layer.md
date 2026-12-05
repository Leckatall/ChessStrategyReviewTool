# ADR-0006: Allow Qt Core in the app layer

- **Status:** accepted
- **Date:** 2026-12-04

## Context

The app layer already links Qt Core. Its session uses `QObject` signals to announce changes to the current position. The opening explorer port and use case are planned to use the same mechanism to publish request results. A Qt-free port would need a separate callback or subscription interface for those results.

## Decision

The app layer may use Qt Core, including in the public headers of its ports and use cases. Qt Core is the only Qt module the app layer may use. Ports and use cases may use Qt signals for notifications.

## Consequences

- Qt signal connections with a receiver or context object disconnect automatically when either endpoint is destroyed. This gives the app layer a way to manage subscriptions without writing its own callback lifetime handling.
- When a port exposes Qt Core types, its callers, adapter implementations and test doubles also depend on Qt Core. Any app-layer undo history must fit the same module limit.
- Use cases can be tested with Qt Core and fake ports, independently of the network and UI.

## Alternatives considered

- **Allow Qt Core and Qt GUI for `QUndoStack` in app, with Qt-free port headers.** Qt-free headers would require a separate notification interface at the port boundary. The Qt GUI allowance would widen the dependency for a prospective undo implementation.
- **Keep the entire app layer Qt-free.** This would require replacing the session's existing Qt notifications and managing subscriptions in application code.

## Links

- [Qt options in the layering design](../architecture/layering-design.md#qt-usage-per-layer)
- [ADR-0001](0001-organise-csrt-into-layers-whose-dependencies-point-inward.md)
- [ADR-0005](0005-reach-the-app-layer-only-through-use-cases.md)
