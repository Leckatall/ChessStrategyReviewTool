---
type: convention
---

# Specification pages

A specification tells producers and consumers exactly which rules a format or protocol requires
them to follow. Use a [feature design page](feature-design-pages.md) for when and how a feature uses
that contract.

## When to write one

Write one when the project publishes a contract that a producer or consumer must be able to follow
independently, such as a file format that persists across releases. Use
[New page, update or split](documentation-conventions.md#new-page-update-or-split) to place a new
contract or a change to an existing one.

## Where it lives

Place the page in `docs/design/specifications/`. Name the file after the contract in kebab case,
such as `repertoire-format.md`, and name the contract in the title. Add an entry to the
[Specifications](../../design/specifications/specifications.md) toctree. Keep images and diagram
sources in a sibling folder named after the file without `.md`. See [Writing pages](writing-pages.md#adding-moving-and-removing-pages) for toctree entries.

## Front matter and status

Set `type: specification`. See
[Front matter and statuses](documentation-conventions.md#front-matter-and-statuses) for the design
statuses and the rendered notes. The status describes how much of the specification is implemented.
The contract version identifies the rules a producer or consumer follows.

For a section awaiting implementation, use the
[planned section marker](feature-design-pages.md#building-in-stages) with the stage name from the
feature design page that covers the work. Link to that page's **Stages** section so readers can
find what the stage delivers.

## Outline

Open by identifying the format or protocol, who uses it and what the page defines. Then use these
sections in order, with headings that name the contract's subject where helpful.

| Section | What it holds |
| --- | --- |
| Structure | The document layout or message sequence. Specify names, types, allowed values, units, required and optional fields, and any ordering or defaults that carry meaning. |
| Versions | How to identify a version, when it changes and which versions this page describes. |
| Compatibility | What producers write and what consumers accept, ignore, migrate or refuse across versions. |
| Validation | Which input is valid, how invalid input is handled and which errors a producer or consumer can observe. |
| Examples (optional) | A small file or exchange that illustrates a rule or a boundary case. |
| Version history | The version, what changed and why, and the effect on existing producers, consumers or files. |

State the rules in direct terms. Use tables when fields or version combinations need to be looked
up. If an example omits fields for readability, say which part of the contract it illustrates.

## What it links to instead of restating

Use [One home for each fact](documentation-conventions.md#one-home-for-each-fact). Record an
architecturally significant choice, such as the versioning policy, in an
[ADR](architecture-decision-records.md). State the rules that follow from the choice in the
specification and link to the ADR for the reasons and alternatives.

Link to [feature design pages](feature-design-pages.md) for when the feature reads or writes the
format, how it presents failures and how the player recovers. Use
[component design pages](component-design-pages.md) for the internal behaviour of readers, writers
and adapters.

## Keeping it current

Version the specification with the contract. In the change that introduces a version, update the
rules for the version and add a **Version history** entry. Keep the rules for versions that are
still supported, including any migration or read-only behaviour required by the contract.

Check passages about implemented behaviour against the code that enforces the contract. Use
[Choosing what to stamp](feature-design-pages.md#choosing-what-to-stamp) to select the code targets
that support those passages.

## How it is checked

| Check | Fails on | Where |
| --- | --- | --- |
| Page type and status | Missing or invalid metadata, a page outside `docs/design/specifications/`, or a malformed `{planned}` directive or one on a page whose status disallows it. | `docs` target and `docs_build` test |
| Code references | Unresolved or malformed references, bare inline code names and other reference errors. | [Code references](code-references.md#how-it-is-checked) |
| Code stamps | Missing or expired stamps. | `docs_refs` test and the hook described in [Code references](code-references.md#how-it-is-checked) |
