# ADR-0005: Reach the app layer only through use cases

- **Status:** accepted
- **Date:** 2026-12-02

## Context

[ADR-0001](0001-organise-csrt-into-layers-whose-dependencies-point-inward.md) sets the direction of the dependency from presentation to app. [ADR-0003](0003-one-source-of-truth-for-every-piece-of-shared-state.md) gives shared state one owner and requires that owner to announce changes.

At recording time, the layering design listed use-case-only access as planned, while its examples showed presenters calling and observing the session directly. A presenter given a session interface can access every capability that interface exposes. The project wants each presenter's app dependencies to be apparent from the types it receives.

## Decision

Presentation accesses the app layer exclusively through use cases. This includes issuing commands, reading session state, and subscribing to change notifications. Each presenter receives use-case types that expose the app capabilities it depends on.

## Consequences

- A presenter's use-case types show which app operations, state reads, and notifications it relies on.
- The app must expose the state reads and notifications that presenters need through use cases. This adds a boundary interface to maintain between presenters and the session.
- Shared state and its change announcements remain the responsibility of the state owner under ADR-0003. The notification mechanism is a separate design choice.

## Alternatives considered

The available evidence does not establish which alternatives were considered.

## Links

- [Layering design](../architecture/layering-design.md)
