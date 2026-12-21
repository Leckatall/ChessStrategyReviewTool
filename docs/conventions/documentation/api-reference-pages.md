---
type: convention
---

# API reference pages

API reference pages show which interfaces a header exposes and how to use its public entities.
Doxygen reads the headers' doc comments into XML and Breathe renders them on the site. Use a
[component design page](component-design-pages.md) for a shared component's responsibilities,
guarantees and collaborators.

## When to write one

Write a reference page for each new header in a covered layer. `INPUT` in `docs/Doxyfile` names
the covered layers, currently `src/domain`, `src/app` and `src/presentation`. Add a layer index
when bringing another layer under the API reference and Doxygen check.

## Where it lives

Keep one index per layer at `docs/api/<layer>.md`, titled for the layer, such as “Domain layer”.
List the index in the API reference toctree in the [site index](../../index.md). Keep one page
per header under `docs/api/<layer>/`, with a kebab-case filename after the header's subject.
Title it with the header's class or the names of the entities it declares. List the page in the
layer index's hidden toctree and link to it in the corresponding source folder section. Keep any
page assets in a folder beside the page with the same name as the file stem.

## Front matter and status

Set `type: api-reference` on layer indexes and header pages. API reference pages have no `status`.
See the [front matter rules](documentation-conventions.md#front-matter-and-statuses) for the
metadata format.

## Outline

Follow the [domain layer index](../../api/domain.md) for the index structure.

1. Start with the layer's title and a brief account of what its public headers provide.
2. Add a `##` heading per source folder. Under it, link to each header page with a short
   description to help the reader find the right interface.
3. End with the hidden toctree of those pages in the same order.

On a header page, start with the title and show the `#include` spelling. Then add one Breathe
fence per entity, using a fully qualified name and the directive for its kind, such as
`doxygenclass`, `doxygenstruct` or `doxygenenum`. Use a `##` heading per entity when the header
has several. The site's `breathe_default_members` setting supplies the member options. A class
page such as the [Board reference](../../api/domain/board.md) uses this form.

````markdown
---
type: api-reference
---

# Board

`#include "chess/board.h"`

```{doxygenclass} csrt::domain::Board
```
````

The [PieceType and PieceData reference](../../api/domain/piece.md) shows a header page covering
several entities. The site's API reference extension lays out generated member groups as sections
with signature tables that link to the member documentation.

## Adding a layer

1. Write the layer's header doc comments following the [Comments convention](comments.md).
2. Add the layer's source directory to `INPUT` in `docs/Doxyfile`. The docs build now runs the
   Doxygen check over that layer's headers.
3. Add the layer index and one reference page per header. Register them in the site and layer
   toctrees as described under [Where it lives](#where-it-lives).
4. Build the docs and open the layer index and its pages to check that they render the intended
   declarations.

## What it links to instead of restating

Keep signatures and API behaviour in the header doc comments so all generated entries use the
same source. The [Comments convention](comments.md) governs what those comments say and how to
write them. Link to the [layering design](../../architecture/layering-design.md) for a layer's
place in the system and to the relevant design pages for how callers use its interfaces together.
See [One home for each fact](documentation-conventions.md#one-home-for-each-fact).

## Keeping it current

Change the header doc comments in the same change as the interface. Update affected Breathe
directives when an entity changes name or kind. Keep the layer index and its toctree in step when
headers are added, moved or removed. Record the reason for a design change on the associated
design page or in its ADR when the decision meets the
[ADR scope rule](architecture-decision-records.md#scope).

## How it is checked

| Check | Fails on | Where |
| --- | --- | --- |
| Page metadata | Missing or invalid type, a page outside its type's folder, or a status on an API reference page | `docs` target and `docs_build` test |
| Doxygen | Missing public doc comments or other Doxygen warnings in a covered layer | `docs` target and `docs_build` test |
| Breathe | A directive naming an entity that Doxygen's XML does not contain | `docs` target and `docs_build` test |
| Sphinx and MyST | Broken documentation links or a page missing from the toctree | `docs` target and `docs_build` test |
| Review | A missing reference page for a header in a covered layer | The change that adds the header or brings the layer under the reference |

Check header-to-page coverage in review. The build checks the pages and directives that exist.
