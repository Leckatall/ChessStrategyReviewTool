---
type: convention
---

# Component design pages

A component design page tells callers what they can rely on, including what state the component
owns, which invariants it maintains and when it announces changes. Use a
[feature design page](feature-design-pages.md) to follow a player's action across components.

## When to write one

Write one for a component several features use, or for a component whose behaviour is intricate
enough to need a page. Cover one component or a tightly coupled pair that readers always need to
understand together. Put a mechanism owned by one component on that component's page. Put
project-wide rules on the relevant [architecture page](architecture-pages.md), such as
[Layering design](../../architecture/layering-design.md).
See [New page, update or split](documentation-conventions.md#new-page-update-or-split) when the
boundary of a page needs to change.

## Where it lives

Place the page in `docs/design/components/`. Name the file after the component in kebab case and
use the component's name as the title. Add an entry to the
[Components](../../design/components/components.md) toctree. Keep images and diagram sources in a
sibling folder named after the file without `.md`. See
[Writing pages](writing-pages.md#adding-moving-and-removing-pages) for toctree entries.

## Front matter and status

Set `type: component-design`. See
[Front matter and statuses](documentation-conventions.md#front-matter-and-statuses) for the design
statuses and the rendered notes. A component page normally starts `built`. See
[Keeping it current](#keeping-it-current) for where to describe changes to shared components.

## Outline

Open with the component's responsibility and scope in two or three sentences. Then use these
sections in order.

| Section | What it holds |
| --- | --- |
| State and invariants | The state the component owns, when it changes and what must always hold. |
| Operations and notifications | What each operation changes or returns, which requests it refuses, and what it announces and in what order. |
| Collaborators | Which callers use the component and which collaborators it calls through each port. |
| Failure behaviour | How failures reach callers, what state survives a failure and how a caller can recover when recovery is supported. |
| Tests | Links to the suites that check the component's invariants and behaviour. |
| Design decisions (optional) | Choices specific to the component, the alternatives considered and the reasons for the choices. |
| Design changes (optional) | Dated entries recording changes of design and their reasons. |

When timing matters, describe what callers can observe before an operation returns and what they
learn later. Use a table or a diagram when it clarifies the order of state changes and notifications.

## What it links to instead of restating

Follow [One home for each fact](documentation-conventions.md#one-home-for-each-fact). Link to
[feature pages](feature-design-pages.md) for the end-to-end flows that use the component. A
feature can link back to this page without stamping the implementation targets the link points to.

Link to the relevant [API reference entries](api-reference-pages.md) for signatures, the
[Test index](../../testing/test-index.md) for individual test cases and an
[ADR](architecture-decision-records.md) for the rationale behind an architectural choice.
Link to a [specification](specification-pages.md) when the component implements a format or
protocol.

## Keeping it current

Keep planned changes to a shared component on the feature page while designing the feature. When
the code lands, move the new responsibilities to the component page and update its invariants,
operations, collaborators and failure behaviour as affected. The feature page then links to the
component page from the flow that uses it.

Use [Choosing what to stamp](feature-design-pages.md#choosing-what-to-stamp) to select code targets
and review dependent prose, tables and diagrams. Keep the reasons for changes to the component's
own design in its **Design changes** section, using the same approach as
[Feature design pages](feature-design-pages.md#keeping-it-current).

## How it is checked

| Check | Fails on | Where |
| --- | --- | --- |
| Page type and status | Missing or invalid metadata, a page outside `docs/design/components/`, or a malformed `{planned}` directive or one on a page whose status disallows it. | `docs` target and `docs_build` test |
| Code references | Unresolved or malformed references, bare inline code names and other reference errors. | [Code references](code-references.md#how-it-is-checked) |
| Code stamps | Missing or expired stamps. | `docs_refs` test and the hook described in [Code references](code-references.md#how-it-is-checked) |
