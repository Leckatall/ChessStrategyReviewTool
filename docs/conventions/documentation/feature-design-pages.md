---
type: convention
---

# Feature design pages

A feature design page follows one thing a player can do through the layers, from the first design
through the built feature. Use a [component design page](component-design-pages.md) to explain
behaviour shared by several features.

## When to write one

Write the design before implementation when it has real alternatives or needs several stages.
Otherwise, describe it in the same change that builds it. Keep the feature's design on one living
page as it evolves. A planned extension that lets the player do a different thing gets its own
feature page. Use [New page, update or split](documentation-conventions.md#new-page-update-or-split)
to decide whether to create a page, update one or split one.

## Where it lives

Place the page in `docs/design/features/`. Name the file after the feature in kebab case, such as
`opening-explorer.md`, and use the feature's name as the title. Match the requirements page's file
name when there is one. Add an entry to the [Software design](../../design/software-design.md)
toctree. Keep images and diagram sources in a sibling folder named after the file without `.md`.
See [Writing pages](writing-pages.md#adding-moving-and-removing-pages) for toctree entries.

## Front matter and status

Set `type: feature-design`. See
[Front matter and statuses](documentation-conventions.md#front-matter-and-statuses) for how to set
and update design statuses and what notes they render.

## Outline

Open with what the feature lets the player do, who it serves and which requirement IDs it satisfies.
State what the page covers and link to the pages that cover related behaviour. Then use these
sections in order. Give each interaction its own descriptive heading where that helps navigation.

| Section | What it holds |
| --- | --- |
| Goals and non-goals | The design's aims and limits within the scope of the requirements. |
| Using it | What the player sees and does, including current limitations. |
| Components and state | The participating components and a table of state owners. Use a diagram to show how the components fit together. |
| Flows | The significant interactions across layers, shown as numbered steps or sequence diagrams. |
| Details (optional) | Mechanisms specific to the feature's own classes, such as its widgets or view models. |
| Failure behaviour | What the player sees and what state is kept on errors, bad input or a lost connection, where applicable. |
| Design decisions | The feature-level choices, alternatives considered and reasons for choosing or rejecting them. |
| Open questions (while proposed or partly built) | What still needs a decision and which stage must settle it. |
| Stages (while proposed or partly built) | What each stage delivers, the requirement IDs it satisfies and its state. A built page can keep this as a short history. |
| Tests | Links to the relevant Test index suites and any feature-specific testing approach. For planned behaviour, say how each acceptance criterion will be checked. |
| Design changes | Dated entries explaining design changes made during implementation. |
| Related | Links to the requirements, ADRs and specifications that apply. |

Draw diagrams at the level of components and their interactions. Show the participants, calls and
notifications that the reader needs to follow the flow. See
[Images and diagrams](writing-pages.md#images-and-diagrams) for source and export rules.

## Building in stages

The page status summarises its sections. In a `proposed` or `partly built` design, open each section
that describes code still to be written with an empty `{planned}` directive directly under the
heading. Its argument names the stage that builds the section.

```markdown
## How Add line chooses the moves

:::{planned} Stage 3
:::
```

The example renders as **Planned: Stage 3.** This section describes code that isn't written yet.
Write the section in the indicative, as if the code were built. For example, write “Add line walks
the history from the root.”

Use plain inline code for a planned class or function whose name has no match in the symbol index.
Once the symbol appears in the index, the build flags the bare name. Check the passage against the
implementation and change the name to a `{cref}`. Name planned files by role, such as “the
repertoire reader”. The build rejects bare project paths on design pages and `{cref}` links to
files that do not exist. Reference and stamp any existing code the section relies on. See
[Code references](code-references.md#what-must-be-a-reference).

In **Stages**, list what each stage delivers, the requirement IDs it satisfies and whether it is
planned or built. Record the date when a stage is built. Keep the reasons for feature-level choices
in **Design decisions** and record changes discovered while building in **Design changes**.

When a stage lands, make these updates in the same change as the code.

1. Remove the `{planned}` markers from the sections the stage builds. Check the text and diagrams
   against the code, then [stamp the references](code-references.md#stamps).
2. Move the new responsibilities of shared components to their
   [component design pages](component-design-pages.md#keeping-it-current), and link to them from
   the feature page.
3. Record the stage as built in **Stages** and apply the
   [design status rules](documentation-conventions.md#front-matter-and-statuses).

If the feature is abandoned, set the page to `withdrawn`. If another design replaces it, set the page
to `superseded` and name the replacement with `superseded-by`. Keep the page and its design
decisions as a record. See
[Living pages and records](documentation-conventions.md#living-pages-and-records).

## What it links to instead of restating

Use [One home for each fact](documentation-conventions.md#one-home-for-each-fact) to place shared
material. On a feature page, make these links where the reader needs them.

- Link to each shared component's design page, with one sentence describing how the feature uses it.
- Cite the [requirement IDs](requirements-pages.md#requirement-ids) in the requirements page of the
  same slug.
- Link to the applicable [ADR](architecture-decision-records.md) and state how the choice affects
  the feature.
- Link to the relevant [API reference](api-reference-pages.md) entries for signatures and to the
  relevant [Test index](../../testing/test-index.md) suites for what individual tests check.
- Link to a [specification](specification-pages.md) for the exact rules of a format or protocol.

## Keeping it current

Update the page in the same change as the behaviour it describes.

When building exposes a design flaw, revise the affected sections and add a dated **Design changes**
entry with what changed, why and which stage exposed the flaw. Update any affected **Design
decisions** entry and keep the previous choice among the rejected alternatives, with the reason it
failed. Reserve the change history for changes of design.

### Choosing what to stamp

On every design page, reference code whose change could make a passage inaccurate. Pick the
operations, signals or marked regions that establish the behaviour the passage explains. A helper
needs a stamp when the explanation relies on what the helper does. When a stamp expires, review
the dependent prose, tables and diagrams against the code before renewing it. See
[Code references](code-references.md#stamps) for the stamping procedure.

## How it is checked

| Check | Fails on | Where |
| --- | --- | --- |
| Page type and status | Missing or invalid metadata, a page outside `docs/design/features/`, or a malformed `{planned}` directive or one on a page whose status disallows it. | `docs` target and `docs_build` test |
| Code references | Unresolved or malformed references, bare inline code names and other reference errors. | [Code references](code-references.md#how-it-is-checked) |
| Code stamps | Missing or expired stamps. | `docs_refs` test and the hook described in [Code references](code-references.md#how-it-is-checked) |
