---
type: convention
---

# Documentation conventions

The documentation helps players learn a feature, contributors change the code, and the project
owner review requirements and designs. Use this guide to choose a page type, find where a fact
belongs, or decide whether to write, update or split a page. For links, markup and page layout,
see [Writing pages](writing-pages.md).

## Page types

Choose the type by the question the page answers. The [site contents](../../index.md) lead to
Architecture, Product requirements, Software design, Test index, Conventions and API reference.
The table shows each type's home relative to `docs/` and links to the rules for that type. The
build generates it from the same definitions it uses to check pages.

[Architecture Decision Records (ADRs)](architecture-decision-records.md) record architecturally
significant decisions. They live in `adr/` and put their status in a Markdown metadata list.
ADRs have no front matter.

```{page-type-table}
```

- [Requirements pages](requirements-pages.md) define what a feature must let a player do.
- [Architecture pages](architecture-pages.md) describe the structure and rules that hold across features.
- [Feature design pages](feature-design-pages.md) explain how a feature works end to end.
- [Component design pages](component-design-pages.md) explain what a shared component owns and guarantees.
- [Specification pages](specification-pages.md) define the exact contract of a format or protocol.
- [Test strategy](test-documentation.md#test-strategy) sets out what each layer's tests cover.
- [Test index](test-documentation.md#test-index) lists the tests and what each checks.
- [Convention pages](convention-pages.md) state project rules for recurring work.
- [API reference pages](api-reference-pages.md) describe the interfaces callers use.

### Product overview

The product overview at [index.md](../../index.md) explains what ChessStrategyReviewTool (CSRT)
is for and what players can do today. Its Key concepts section introduces the terms a new reader
needs. Once the glossary exists, link to each definition with `{term}` and use the overview to
explain how the concepts fit together. The overview also links to further reading and holds the
site's top-level tables of contents.

### Roadmap

Write the roadmap at `product/roadmap.md`. List the features and their current state, with links
to each feature's requirements and design pages where they exist. Leave the stages on the
feature design page. In `index.md`, add a toctree for the roadmap immediately before Product
requirements.

### Glossary

Write the glossary at `glossary.md`. Define each project term once in a Sphinx `glossary`
directive. Link to the definition from other pages with the `{term}` role. In `index.md`, add
a toctree for the glossary immediately before API reference.

### Group pages

A group page gives readers a starting point. It explains what the group covers and helps them
find the page that answers their question. Use `group` for a root page that serves that purpose
alone, as in [Software design](../../design/software-design.md). A root page that also answers a
question in its own right takes the corresponding type. This guide is `convention`, and the
[Architecture overview](../../architecture/architecture-overview.md) is `architecture`.
For navigation markup, see [Groups and tables of contents](writing-pages.md#groups-and-tables-of-contents).

## Front matter and statuses

Start each page other than an ADR with a YAML front-matter block between `---` lines. Put these
keys in order before any other keys, such as `code-refs`.

1. `type` is required. Use a value from the [page types table](#page-types) and put the page in
   that type's home.
2. `status` is required for requirements, feature design, component design and specification
   pages. Use a value allowed by the type. Omit the key for every other type.
3. `superseded-by` is required only for `superseded` pages. Give the path to the existing
   replacement page, relative to the page being superseded.

```markdown
---
type: feature-design
status: superseded
superseded-by: replacement-feature.md
---
```

Sphinx renders the status note directly after the page title. Set the status in front matter
and leave the note to the build. `built` and `implemented` have no note. In the notes below,
*Title* is displayed as a link to the replacement page with its title as the link text.

### Design statuses

Feature design, component design and specification pages share these statuses.

| `status` | Meaning | Note |
| --- | --- | --- |
| `proposed` | The design is written and all of its implementation is pending. | **Status: proposed.** This design isn't built yet. |
| `partly built` | Some stages are built. Each section describing future code opens with `{planned}`. | **Status: partly built.** Sections marked as planned describe code that isn't written yet. |
| `built` | The code exists and every passage that describes it references stamped code. | None |
| `superseded` | The replacement takes over. Keep this page and its design decisions as a record. | **Status: superseded** by *Title*. This page is kept as a record. |
| `withdrawn` | The design is abandoned with no replacement. Keep the page as a record. | **Status: withdrawn.** This design won't be built. The page is kept as a record. |

Update the status in the change that builds a stage. Use `{planned}` to mark sections describing
code still to be written, following [Building in stages](feature-design-pages.md#building-in-stages).

### Requirements statuses

| `status` | Meaning | Note |
| --- | --- | --- |
| `proposed` | The requirements are put forward for the project owner's review and can be edited freely. | **Status: proposed.** These requirements are put forward for review and aren't agreed yet. |
| `accepted` | The requirements are agreed and steer the work. From acceptance onward, each change of meaning gets a dated Changes entry. | **Status: accepted.** These requirements are agreed and steer the work, but aren't all built yet. |
| `implemented` | The requirements are built. | None |
| `superseded` | The feature's purpose has changed. The replacement page defines the new requirements. | **Status: superseded** by *Title*. This page is kept as a record. |
| `withdrawn` | The requirements were dropped with no replacement. | **Status: withdrawn.** These requirements were dropped. The page is kept as a record. |

Only the project owner sets `accepted`, `superseded` or `withdrawn` on a requirements page.

## Living pages and records

ADRs are point-in-time records of a decision. Keep the body of an accepted ADR as the record of
the original decision. Record later changes to how it should be read as
[ADR amendments](architecture-decision-records.md#amendments).

Other pages are living. Update them in the same change that makes them out of date. When a page
is superseded or withdrawn, keep it as a record with that status.

- On a requirements page, record each change of meaning after acceptance in **Changes**. Date
  the entry and name the affected requirement IDs and the reason for the change.
  [Keeping requirements current](requirements-pages.md#keeping-it-current)
- On a feature or component design page, use **Design changes** to record why the design changed.
  [Keeping feature designs current](feature-design-pages.md#keeping-it-current),
  [keeping component designs current](component-design-pages.md#keeping-it-current)
- On a specification page, include the reason for each change in its **Version history** entry.
  [Keeping specifications current](specification-pages.md#keeping-it-current)

Git shows what changed. These entries explain why.

## One home for each fact

Give each fact one place where it is defined and maintained. Link to that home when another page
needs it. A sentence of orientation before the link can explain why the reader should follow it.

| Fact | Its home | What other pages do |
| --- | --- | --- |
| What CSRT is for and what players can do today | [Product overview](#product-overview) | Link to the overview for product context. |
| Which features exist or are planned, and their progress | [Roadmap](#roadmap) | Link to the roadmap for the product-wide view and keep design stages on the feature page. |
| Meaning of a project term | [Glossary](#glossary) | Link to the term where a reader needs a definition. |
| What the player needs from a feature | [Requirements page](requirements-pages.md) | Cite the relevant requirement IDs and link to the section that contains them. |
| Structure and rules that hold across features | [Architecture page](architecture-pages.md) | Link to the applicable rule and explain how it applies here. |
| Why an architecturally significant choice was made | [ADR](architecture-decision-records.md) | Link to the decision and state what follows from it here. |
| How a feature works and why its design choices were made | [Feature design page](feature-design-pages.md), with rationale and alternatives in **Design decisions** | Link to the relevant flow or decision. Within the feature page, refer to the decision from the flow that uses it. |
| What a shared component owns, guarantees and announces | [Component design page](component-design-pages.md) | Describe how the feature uses the component and link to its design. |
| Exact keys and rules of a format or protocol | [Specification page](specification-pages.md) | Link to the contract and explain where it is used. |
| What each layer's tests are responsible for | [Test strategy](test-documentation.md#test-strategy) | Link to the strategy when discussing how to cover a behaviour. |
| What a particular test checks | Test doc comment, shown in the [Test index](../../testing/test-index.md) | Link to the suite in the index. |
| Project rules for writing code or documentation | [Convention page](convention-pages.md) | Link to the rule where it applies. |
| Class interfaces and signatures | [API reference](api-reference-pages.md), generated from header doc comments | Link to the API page. Use [code references](code-references.md) to name code on design pages. |

## Scope of a page

Open each page with a sentence that says what it covers. State where that coverage ends and link
to the page that covers the adjacent subject. For example, a feature design follows one thing a
player can do from start to finish and points to the designs of the shared components it uses.
Find the scope of each type in its convention via the [page types table](#page-types).

## New page, update or split

1. If the change makes an architecturally significant choice, write an ADR and link to it from
   the affected pages. [ADR scope](architecture-decision-records.md#scope)
2. Are you documenting work that is still planned? Start a `proposed` page for a new feature or add
   `{planned}` sections to the existing feature's page.
   [When to write a feature design](feature-design-pages.md#when-to-write-one)
3. Did implementation reveal a design flaw? Revise the current design and record the reason.
   [Keeping feature designs current](feature-design-pages.md#keeping-it-current)
4. Is a planned stage now built? Bring its sections and the page status up to date with the code.
   [Building in stages](feature-design-pages.md#building-in-stages)
5. If a living page already covers what changed, update that page with the change. Check the
   affected references and renew stamps after reviewing them. An expired stamp points to the
   page and the passages that depend on the changed code. [Stamps](code-references.md#stamps)
6. If two or more pages need the same component or mechanism explained, give it a component page
   and replace the repeated explanations with links. Two pages stamping the same target is a
   signal to check for overlap. [When to write a component design](component-design-pages.md#when-to-write-one)
7. Apply the split test after the update. Keep parts that readers use together and that change
   together on one page, with headings. For other parts, split when at least two of these hold.

   - Another page needs part of the material. This is the strongest sign. Extract that part and
     link to it from both pages.
   - The stamps fall into groups that change independently.
   - The page covers separate features that are planned or built on their own schedules. Built
     and planned stages of one feature belong together.
   - The material serves readers with different needs, such as a player learning a feature and
     a maintainer changing it.
   - The page's scope takes more than one sentence to describe.

   A page over about 300 lines or 60 stamps is a prompt to apply the test. Base the decision on
   the signs above.

## How the documentation is checked

| Check | Fails on | Rules |
| --- | --- | --- |
| `docs` target and `docs_build` test | Any Sphinx warning, including broken links, anchors, toctree entries or snippets, invalid code references, invalid page types or statuses, and warnings from Doxygen or the Test index. | [Writing pages](writing-pages.md), [Code references checks](code-references.md#how-it-is-checked), [Page types](#page-types), [Front matter and statuses](#front-matter-and-statuses), [Comments checks](comments.md#how-it-is-checked), [Test index rules](test-documentation.md#test-index) |
| `docs_refs` test | Code-reference errors and missing or expired stamps. | [Code references checks](code-references.md#how-it-is-checked) |
| `test-comments` target and `docs_test_comments` test | Missing doc comments in `tests/`. | [Comments checks](comments.md#how-it-is-checked) |
| `docs_refs_selftest` test | A failing unit test of the code-reference checker. | [Code references checks](code-references.md#how-it-is-checked) |
| `docs_diagrams_selftest` test | A failing test of the Sphinx diagram extension with the project's theme and fonts. | [Images and diagrams](writing-pages.md#images-and-diagrams) |
| `docs_page_types_selftest` test | A failing test of the page-type extension, including its validation and rendering. | [Page types](#page-types), [Front matter and statuses](#front-matter-and-statuses) |
| Pre-commit hook, when enabled | The same code-reference and stamp errors as `docs_refs`, checked against the staged versions. | [Code references checks](code-references.md#how-it-is-checked) |
| Live preview | Preview only. Use the `docs` target for validation. | [Building and previewing](writing-pages.md#building-and-previewing) |

## Shared writing rules

- Follow the page and markup rules in [Writing pages](writing-pages.md).
- Sphinx resolves `{cref}` on every page. Design pages also require references for inline
  project symbols and paths, and stamps for the code they describe. [Code references](code-references.md)
- Follow [Comments](comments.md) for source and test doc comments, including the ones that feed
  the API reference and Test index.

```{toctree}
:hidden:

requirements-pages
architecture-pages
architecture-decision-records
feature-design-pages
component-design-pages
specification-pages
test-documentation
api-reference-pages
convention-pages
writing-pages
code-references
comments
```
