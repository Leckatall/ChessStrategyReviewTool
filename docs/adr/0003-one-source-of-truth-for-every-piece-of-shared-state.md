# ADR-0003: One source of truth for every piece of shared state

- **Status:** accepted
- **Date:** 2026-12-02

## Context

When this ADR was recorded, the same state was held in several classes, none of which was defined as the truth:

- The current position was held by a `domain::Board` that `BoardTableViewModel` changed through a reference, and separately as FEN values in `RepertoireViewModel` and `ExplorerViewModel`. The composition root forwarded the board view model's `boardChanged` signal to each of them to keep them in step.
- The open repertoire was held by `RepertoireService`, and `RepertoireViewModel` changed it directly through a reference, without going through the service.

The [layering design](../architecture/layering-design.md#where-state-lives) already lists board and repertoire state held in several places as a difference from the target design.

When several classes each hold a copy of the same state and none is defined as the truth, the copies can disagree, and nothing decides which one is correct. When a class changes shared state without going through the class that holds it, that holder cannot tell anyone else that the state changed.

## Decision

Every entity, and every piece of state that more than one component depends on, has exactly one owning class, which is its single source of truth. What that owner holds is, by definition, the current value. Shared state changes only when its owner makes the change, and the owner announces each change.

Other components may hold copies, such as snapshots for display, caches, or working copies being edited. A copy is never authoritative. A change made to a copy has no effect on the shared state until the owner accepts it.

This decision governs who owns shared state and how it may be changed. It does not govern which layer an owner lives in, how changes are announced, how or whether state is persisted, or state that only one component uses, such as a widget's own screen state.

## Consequences

- The question "what is the current value of X?" has one answer, and new shared state has a known shape: an owner, and readers that take copies from it.
- Every piece of shared state needs an owning class and a way to announce changes, which adds classes and indirection where passing a reference around would have been enough to make it work.
- A component that holds a copy has to cope with that copy going out of date, and replace it when the owner announces a change.
- The existing code does not conform. View models holding a `Board&` or their own FEN as the current position, and `RepertoireViewModel` changing the repertoire through a reference, are nonconforming debt until they are migrated.

## Alternatives considered

- **Each feature holds the state it needs, and the copies are kept in step with signals,** as the code did when this ADR was recorded. Rejected because no copy is defined as the truth, so when copies disagree nothing decides which one is correct.

## Links

- [ADR-0001](0001-organise-csrt-into-layers-whose-dependencies-point-inward.md)
- Layering design: [where state lives](../architecture/layering-design.md#where-state-lives).

## Amendments

- 2026-12-10: The layering design dropped the ownership gap described in Context because
  `Session` in `src/app/session/session.h` now owns the current position used by the board and
  explorer use cases. The legacy repertoire service and view model were removed in `5759d4c`.
