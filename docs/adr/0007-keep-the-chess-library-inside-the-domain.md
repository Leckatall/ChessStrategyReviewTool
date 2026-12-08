# ADR-0007: Keep the chess library inside the domain

- **Status:** proposed
- **Date:** 2026-12-07
- **Amends:** [ADR-0001](0001-organise-csrt-into-layers-whose-dependencies-point-inward.md)

## Context

The domain implements chess rules on top of a third-party, header-only chess library, fetched at configure time from its `master` branch without a pinned version. When this ADR was recorded:

- The domain's public headers for the board and for squares and moves included the library's header, and library types appeared in their public interfaces.
- Because of those includes, the domain linked the library publicly, so every target that linked the domain could include the library's header.
- The presentation layer did so directly, to turn a UCI move into standard algebraic notation for the explorer table.
- Every app, presentation and UI source that used squares, pieces or arrows parsed the library's header, about 5,500 lines.

[ADR-0001](0001-organise-csrt-into-layers-whose-dependencies-point-inward.md) lets a layer use anything its dependencies depend on. Read literally, that covers the domain's chess library, so nothing stopped library types from spreading through the layers, and every such use tied that layer to the library's interface.

## Decision

The chess library is an implementation detail of the domain. Only the domain's own source files use it. No domain header includes it or exposes its types, and no other layer uses it directly. Any chess operation another layer needs, such as writing a move in standard algebraic notation, is offered by the domain in domain types.

The build enforces this: the domain links the library privately, so its header is not on any other target's include path.

This narrows ADR-0001's rule that a layer may use anything its dependencies depend on: domain types remain available to every layer, but the domain's chess library does not.

## Consequences

- The domain can upgrade, patch or replace the chess library without changing any other layer, as long as its own interface stays the same.
- A domain header that includes the library breaks the build of the first other target that includes it, so a leak is caught at compile time rather than in review.
- Sources outside the domain no longer parse the library's header.
- Every chess operation another layer needs must first be added to the domain, which is more work than calling the library where it is needed.
- A domain class that holds library state must keep it out of its header, behind an indirection defined in its source file. That costs an allocation per object and makes copying something the class must provide explicitly.

## Alternatives considered

- **Keep linking the library publicly.** Rejected because nothing would then stop library types spreading through the layers.
- **Hide library state in a fixed-size buffer in the header instead of behind a pointer.** Rejected because the buffer's size is tied to the library's types, and the library is fetched from `master` without a pinned version.
- **A domain-owned abstract rules interface with the library as one implementation.** Rejected because no second chess library or engine is expected to implement those rules.

## Links

- Layering design: [its dependency rules](../architecture/layering-design.md#dependency-rules).
