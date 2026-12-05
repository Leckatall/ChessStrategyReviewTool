# ADR-0004: Build the composition root as a library that executables link

- **Status:** accepted
- **Date:** 2026-12-02

## Context

[ADR-0002](0002-keep-the-composition-root-free-of-application-behaviour.md) limits the composition root to constructing the application's objects, and leaves open whether it is built as a library. [ADR-0001](0001-organise-csrt-into-layers-whose-dependencies-point-inward.md) forbids every layer from depending on main, but says nothing about other executables.

Until this decision, the layering design described main as not a library, and listed a planned decision that only the executable compiles it.

A tool that captures screenshots of the application is planned. It needs the same object graph that the application builds. Without a shared composition root, each such tool would have to repeat the graph's construction, and that copy could drift from the application's.

## Decision

The composition root is built as a library that constructs the whole application object graph. Executables in this repository link it: the application itself, and tools that need the whole application. No layer links it.

Process entry (`main`) stays outside the library, in each executable.

This decision does not govern whether the library is linked statically or dynamically, how it is packaged for projects outside this repository, or how much of the object graph it exposes.

## Consequences

- Tools build exactly the application's object graph, without a second copy of its wiring.
- Process setup that every executable needs, such as metatype registration, lives in the library rather than only in the application's entry point.
- The composition root's interface becomes something tools depend on, so changing it can break them. There will be pressure to expose more of the object graph over time.
- The library's interface names types from every layer, so anything that links it sees all of them. This is acceptable only because executables are its sole consumers.
- Tools inherit the application's runtime requirements, such as files it expects beside the executable or in the working directory.
- Tests still build the small object graphs they need rather than the production root.

## Alternatives considered

- **Compile the composition root only into the application's executable.** This was the layering design's earlier position. It was rejected because tools would have to duplicate the object graph's construction.
- **Split the library into a headless core (data adapters and the app layer) and a GUI part built on it.** It was rejected because no tool is expected to run without the GUI, so the split would only add a target.

## Links

- [ADR-0001](0001-organise-csrt-into-layers-whose-dependencies-point-inward.md)
- [ADR-0002](0002-keep-the-composition-root-free-of-application-behaviour.md)
- Layering design: [the composition root](../architecture/layering-design.md#the-composition-root).
