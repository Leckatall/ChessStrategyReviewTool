---
type: convention
---

# Architecture pages

Architecture pages explain how ChessStrategyReviewTool is organised and which rules apply across
features. Put a feature's request flows and the classes that carry them out on its
[feature design page](feature-design-pages.md).

## When to write one

Write an architecture page for a system-wide structure or boundary that needs its own explanation.
Cover the layers and their responsibilities, the dependencies allowed between them, the ownership
of shared state, and the ports through which layers and adapters collaborate. Use the
[Architecture overview](../../architecture/architecture-overview.md) for the system's broad shape
and a focused page such as [Layering design](../../architecture/layering-design.md) for the rules
a reader needs to place or connect code. Apply the
[new page, update or split guidance](documentation-conventions.md#new-page-update-or-split) before
adding a focused page.

## Where it lives

Keep architecture pages in `docs/architecture/`. Name the file in kebab case after the subject and
give it a title that names the structure or boundary it covers. Add the page to the hidden toctree
in [Architecture overview](../../architecture/architecture-overview.md) and link to it from the
overview's text. Keep images and diagram source files in a folder beside the page with the same
name as the file stem. See [Writing pages](writing-pages.md#adding-moving-and-removing-pages) for
site registration.

## Front matter and status

Set `type: architecture`. Architecture pages have no `status`. Call out a planned layer, port or
rule as planned where the text first describes it. See the
[front matter rules](documentation-conventions.md#front-matter-and-statuses) for the metadata format.

## Outline

Open by naming the scope and what the reader can learn from the page. Use the following order.

| Section | What it covers |
| --- | --- |
| System overview or scope | The system and its surroundings on the overview, or the boundary under discussion on a focused page. |
| Structure | The parts and their responsibilities. For layering, identify the layers and the direction of their source dependencies. |
| Boundaries and ownership | Where ports are declared, who uses and implements them, and who owns each kind of shared state. |
| Collaboration (optional) | A cross-layer interaction that illustrates how the architecture works at runtime. |
| Enforcement (optional) | How the rules are enforced and where maintainers can check conformance. |
| Related decisions and further reading | The ADRs behind the rules and the design pages with relevant implementation detail. |

## Code names

The architecture overview describes roles, such as “the explore-position use case”, and links to
the design page that names the class. A focused page can name code where it helps the reader apply
a rule. Use `{cref}` there so a rename that leaves the old name unresolved fails the build. The
[Code references convention](code-references.md#what-must-be-a-reference) defines the role and
limits stamps and the bare-code check to design pages in `docs/design/`.

## Diagrams

Draw at the level of layers, ports and component roles so routine implementation changes rarely
affect the diagram. Make clear whether arrows show source dependencies or runtime interactions.
Use a sequence diagram when the order of calls and notifications across layers matters. Keep
text-based diagram sources beside the page with its assets. Provide light and dark variants of
exported images. Follow
[Writing pages](writing-pages.md#images-and-diagrams) for adding and exporting diagrams.

## What it links to instead of restating

Link each architectural rule to its decision record where one exists. Follow the
[ADR scope rule](architecture-decision-records.md#scope) for deciding where to record the choice
and its rationale. Link to [feature design pages](feature-design-pages.md) for detailed feature
flows and to [API reference pages](api-reference-pages.md) for class interfaces. See
[One home for each fact](documentation-conventions.md#one-home-for-each-fact) for the boundaries
between page types.

## Keeping it current

Update the relevant architecture pages, including their diagrams, in the change that alters the
architecture. Update the prose when a planned part comes into use. Record the reason for an
architecturally significant change in an ADR and link to that record from the page.

## How it is checked

| Check | Fails on | Where |
| --- | --- | --- |
| Page metadata | Missing or invalid type, a page outside its type's folder, or a status on an architecture page | `docs` target and `docs_build` test |
| Code reference resolution | A `{cref}` target that is missing or ambiguous | `docs` target and `docs_build` test |
| Sphinx and MyST | Broken documentation links or a page missing from the toctree | `docs` target and `docs_build` test |
| Review | Diagrams or prose that disagree with the architecture | The change that alters the architecture |
