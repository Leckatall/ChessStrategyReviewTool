# ADR-0002: Keep the composition root free of application behaviour

- **Status:** accepted
- **Date:** 2026-12-01

## Context

[ADR-0001](0001-organise-csrt-into-layers-whose-dependencies-point-inward.md) makes main a separate component that no layer may depend on. It does not decide what main is responsible for.

When this ADR was recorded, `App` in `src/app/` constructed the data-layer services, the view models and the widgets. It also laid out the main window, set the status-bar message, and connected the board, explorer and repertoire view models to one another.

Behaviour placed in main sits outside every layer. No layer can depend on it, so the layers' own tests cannot reach it, and no layer rule governs it.

## Decision

The composition root, main (`src/main/`), only constructs the application's objects and passes each one the collaborators it needs. It defines no application behaviour; what the application does is defined in the classes of the layers.

## Consequences

- Main stays small, and every behaviour belongs to a class in some layer.
- The layout, status-bar and cross-feature behaviour now in `App` needs a home in the layers, possibly in new classes.
- Telling construction apart from behaviour takes judgment, case by case.
- Whether main is built as a library is unaffected.

## Alternatives considered

The available evidence does not preserve any alternatives that were considered.

## Links

- [ADR-0001](0001-organise-csrt-into-layers-whose-dependencies-point-inward.md)
- Layering design: [the composition root](../architecture/layering-design.md#the-composition-root).
