---
type: convention
---

# Writing pages

Name Markdown files in kebab case. Start each page except an ADR with front matter declaring its
type, then put the title in a `#` heading. The build renders status notes from front matter.
[Front matter and statuses](documentation-conventions.md#front-matter-and-statuses)

For an ADR, start with the title and put the metadata list below it. File names beginning with
`NNNN-` are reserved for ADRs. [Architecture Decision Records](architecture-decision-records.md)

## Groups and tables of contents

A group's root page ends with a `:hidden:` toctree listing its child pages in reading order.
The toctree puts the pages in the sidebar. Link to each child in the root page's text too, so
readers on GitHub can follow the same route.

To give a group a root page, list that page in the parent toctree and move the group's entries
to the root page's hidden toctree. Use `Sidebar label <path/to/page>` when the sidebar label
differs from the page title. When a root page replaces a caption, remove that caption. Set the
enclosing toctree's `:maxdepth:` high enough to reach the children. A root page and one level of
children need a depth of at least `2`.

Product requirements, Conventions and API reference are captions in the site index. Conventions
contains the Writing documentation group, whose root page has its own hidden toctree.
[Site index](../../index.md)

## Links and anchors

Link to pages by paths relative to the file you are writing. Give every link text so it is
visible on GitHub as well as on the site.

```markdown
[Layering design](../../architecture/layering-design.md)
```

Use GitHub-style heading anchors for section links. MyST generates them for `#` through `###`
headings. Lowercase the heading, remove punctuation and replace spaces with hyphens. The heading
`## Today's code compared with this design` becomes `#todays-code-compared-with-this-design`.
Rewording a heading changes its anchor. Update the links that use it.

Use `{cref}` on any MyST page to name code and have the build check that the target exists.
Design pages require `{cref}` for inline repository paths and code symbols. Where a checked
reference is optional, a backticked path such as `src/app/` can name a file or directory.
[Code references](code-references.md) · [Code names on architecture pages](architecture-pages.md#code-names)

## Code snippets

Show repository code with `literalinclude`. Delimit the region in the source with a pair of
comments on their own lines, indented to match the code they enclose. In C++, use
`// [docs: request-position-statistics]` and `// [/docs: request-position-statistics]`. Choose
a kebab-case name that describes what the region shows and is unique within the source file.

The include path is relative to the page. Use `:start-after:` and `:end-before:` to select the
region, and `:dedent:` without a value to strip its common indentation.

````markdown
```{literalinclude} ../../../src/app/usecases/explore_position.cpp
:language: cpp
:start-after: "[docs: request-position-statistics]"
:end-before: "[/docs: request-position-statistics]"
:dedent:
```
````

Never use `:lines:`. The line numbers can drift when the file changes. Keep the marker pair
with the region when moving the code and update the include path if the file changes. When
deleting a region, remove the include too. A missing or misspelled marker fails the build.

For a hand-written simplified example, use a plain code fence with the language and name the
file it simplifies in the preceding text. Every `literalinclude` is also a reference to the
marker region it shows. [Code references](code-references.md)

## Markup

Use MyST and Sphinx features where they make a page clearer. Use `note` for information the
reader must see and `warning` for actions that can break something or lose work. The enabled
`colon_fence` extension supports admonitions like this one.

```markdown
:::{note}
The live preview continues after a warning.
:::
```

Use definition lists for terms and their definitions. With `deflist`, put the term on one line
and its definition on the next, starting with `: `.

If a feature needs another extension, add it to `docs/conf.py` and use
`uv add <package>` for any new package dependency.

## Images and diagrams

Write diagrams inline where you explain the relationships. Use a plain `mermaid` fence for
flowcharts and sequence diagrams that should render on both GitHub and the site. Use
`{diagram}` for the site's layer colours, component roles and labelled arrows. Sphinx renders
both themes from one block using the styles in `docs/diagram.toml`.

Give the figure an accessible name with `:alt:`. Say who does what. This example simplifies
the move in [Chessboard](../../design/features/chessboard.md).

````markdown
```{diagram}
:alt: PlayOnBoard asks Session to play a move. Session announces the new position.
:numbered:

layer "App" down @app {
    play = component "PlayOnBoard"
    session = component "Session"
}
play -> session "Play move"
session -> play "Position changed" notification
```
````

Use `:numbered:` for an ordered flow and write the arrows in step order. Calls use solid
arrows. Add `notification` for a dashed arrow. Use `:unnumbered:` for relationships without
a step order, such as source dependencies.

Explain the key relationships in the surrounding text so readers can follow them on a narrow
screen. In the [live preview](#building-and-previewing), switch the site between light and
dark themes and check that labels and arrowheads are clear in both.

### External images

Keep a page's image files in a folder named after the page, beside it. For example, a page
called `board-setup.md` would link to a screenshot with
`![Board with White at the bottom](board-setup/board.png)`. Use a path relative to the page
and write alt text that says what the image shows.

For separate light and dark variants, use two image directives with `:class: only-light`
and `:class: only-dark`. Give both variants alt text.

## Adding, moving and removing pages

Add each new page to a toctree in its intended place in the reading order. Use the group's root
page when it has one. For a group with a caption, use its toctree in `docs/index.md`. The build
reports pages missing from a toctree. The Test index discovers new tests from their comments and
test registrations, so adding a test needs no toctree entry.

When renaming or moving a page, update its toctree entry and every link to it, including section
links. Check the links inside the moved page too, since paths are relative. When removing a
page, remove its toctree entry and update or remove links to it. The build reports broken links.

The ADR toctree finds files by a glob. Follow the ADR convention for registration and for
when an ADR may be removed or replaced. [Architecture Decision Records](architecture-decision-records.md)

## Building and previewing

Run `cmake --build --preset debug -j 8 --target docs` to check changes. Every warning fails the
target. The `docs_build` CTest test runs the same Sphinx check.

Run `./scripts/docs-live.ps1` while writing to preview pages as they change. The script opens
the site in a browser and reloads it when files change. Press Ctrl+C to stop it. Use the `docs`
target to verify the result, since the live preview continues on warnings.

## How it is checked

| Check | Fails on | Where |
| --- | --- | --- |
| Sphinx | Broken page links or heading anchors, pages missing from a toctree, and missing snippet markers | `docs` target and `docs_build` test |
| Inline diagrams | A `{diagram}` block that Sphinx cannot render | `docs` target and `docs_build` test |
| Page types | Missing required front matter, invalid type or status, and pages outside their type's folder | `docs` target and `docs_build` test |
| Code references | Missing or ambiguous reference targets | `docs` target and `docs_build` test |
