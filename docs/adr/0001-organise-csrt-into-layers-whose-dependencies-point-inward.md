# ADR-0001: Organise CSRT into layers whose dependencies point inward

- **Status:** accepted
- **Date:** 2026-12-01

## Context

The code is split into folders named for layers, but the split is not a dependency structure. When this ADR was recorded:

- `src/app/` held the composition root (`App`), which constructs services, view models and widgets.
- `csrt_presentation` linked `csrt_infrastructure`, so UI could see the infrastructure layer as well.
- View models depended on the concrete Lichess explorer and repertoire persistence classes.
- `RepertoireService`, a use case, lived in infrastructure.
- A global include path let every target include every header.

Code that depends on the data layer ends up depending on how that layer is implemented. This was true of presentation in the existing code, and would be true of an application layer that depended on data. The application layer should be the layer everything else depends on, so it cannot also be the component that depends on everything.

The layering design expects, though it is not yet demonstrated, that the application layer can then be tested with fakes, without network access or widgets.

## Decision

CSRT is organised into five layers (domain, app, data, presentation and UI) plus an entry component, main, and every source dependency points inward toward the domain.

- The app layer is the application layer. It depends only on the domain.
- Data and presentation are siblings. Each depends on app, and neither depends on the other.
- UI depends only on presentation.
- Main is separate from app. It is the only component that depends on data, and no layer may depend on it.
- A layer may use anything its dependencies depend on, so every layer may use domain types.

This decision governs which layers exist and which way dependencies between them point. It does not govern where the composition root lives or how it builds the object graph, where interfaces are declared, how the build enforces these dependencies, which Qt modules each layer may use, how changes propagate across the app boundary, where session state lives, or how presentation reaches application behaviour.

## Consequences

- Changing how the data layer is implemented does not affect app, presentation or UI.
- App and domain can be built and tested without any of the outer layers.
- There are more targets, and more indirection: app cannot call data directly, and reaches it only through abstractions that data satisfies.
- Calls from app outward to data and presentation run against the dependency direction. They need interfaces and observation, which is less direct than a plain call.
- The existing code does not conform. Until it is migrated, the following are nonconforming debt: the `src/infrastructure/` layer standing where data belongs, the composition root in `src/app/`, `RepertoireService` in infrastructure, presentation linking infrastructure, and chess helpers in `src/utils/` that the domain uses but that sit outside it.
- Until the build enforces it, this rule is held by convention and review only.

## Alternatives considered

- **Main bundled into app, with the application layer also acting as the composition root.** Rejected because every other layer should depend on the application layer, while a composition root depends on every layer. One component cannot fill both roles.
- **App depending on data.** Rejected because the application layer would implicitly depend on how the data layer is implemented.
- **Presentation depending on data,** as the existing code does. Rejected because presentation code would depend on how the data layer is implemented.

## Links

- Layering design: [its layer table](../architecture/layering-design.md#the-layers) and [its dependency rules](../architecture/layering-design.md#dependency-rules).

## Amendments

- 2026-12-02: The composition root has moved from `src/app/` to `src/main/`, so that item of nonconforming debt now conforms.
- 2026-12-02: The chess helpers have moved from `src/utils/` into the domain, at `src/domain/utils/`, so that item of nonconforming debt now conforms.
- 2026-12-07: Amended by [ADR-0007](0007-keep-the-chess-library-inside-the-domain.md), which excludes the domain's chess library from what other layers may use.
- 2026-12-10: Commit `5759d4c` removed `src/domain/utils/chess.h` with the legacy repertoire
  implementation. In `src/domain/chess/`, `Board` provides legal-move queries and
  `positionAfter()` computes the position reached by a move.
