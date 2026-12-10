---
type: convention
---

# Convention pages

Convention pages give contributors the project's rules for writing code and documentation. Record
a choice of construction technique that meets the [ADR scope rule](architecture-decision-records.md#scope)
in an ADR and link to it from the convention that applies it.

## When to write one

Write a convention when contributors need a common rule or practice they can apply repeatedly.
Give the convention a scope that lets readers tell when each rule applies. Update an existing
convention when the new rule belongs with its subject. See
[New page, update or split](documentation-conventions.md#new-page-update-or-split).

## Where it lives

Keep conventions in `docs/conventions/` and documentation conventions, including this page, in
`docs/conventions/documentation/`. Choose a kebab-case filename and a title that names the subject,
such as [Coding style](../coding-style.md) or [Comments](comments.md). List documentation
conventions in the hidden toctree on the
[Documentation conventions overview](documentation-conventions.md). List the other conventions
in the Conventions toctree in the [site index](../../index.md). Keep any assets beside the page in
a folder with the same name as the file stem.

## Front matter and status

Set `type: convention`. Convention pages have no `status`. See the
[front matter rules](documentation-conventions.md#front-matter-and-statuses) for the metadata format.

## Outline

1. Open by stating what the rules cover and where they apply.
2. State which tool configuration is the source of truth when a tool enforces the rules. Name
   the file and say that its settings govern the check if the prose and configuration disagree.
   [Coding style](../coding-style.md) does this for `.clang-tidy` and `.clang-format`.
3. Give each set of rules a heading that describes the subject. State the rules directly and
   put the exceptions and examples with the rules they illustrate.
4. Add setup or background sections (optional) when contributors need them to apply the rules.
5. End with `## How it is checked` and a table with the columns Check, Fails on and Where. Name
   the target, test or review where an issue is found. Say when a tool reports a warning without
   failing the check. A group's root page may put that table under its own fixed heading and
   replace Where with a Rules column linking to the relevant guidance.

## Examples

Use `literalinclude` for examples from the repository. Include just the marked region that
illustrates the rule so the example follows changes to the source. The
[Comments convention](comments.md#what-gets-a-doc-comment) uses this form to show a private
member's doc comment.

````markdown
```{literalinclude} ../../../src/app/session/explorer_session.h
:language: cpp
:start-after: "[docs: comment-private]"
:end-before: "[/docs: comment-private]"
:dedent:
```
````

Follow [Writing pages](writing-pages.md#code-snippets) for snippet markers and inclusion options.

## What it links to instead of restating

Link to the configuration for the exact settings a tool enforces and to the applicable ADR for
the reason behind an architecturally significant choice. Link to neighbouring conventions when
they govern a different part of the same work. See
[One home for each fact](documentation-conventions.md#one-home-for-each-fact).

## Keeping it current

Update the convention in the change that alters a rule, its tools or its checks. Keep examples,
commands and the checks table aligned with what contributors run. Record the reason in the
change description and in the linked ADR when the decision meets the
[ADR scope rule](architecture-decision-records.md#scope).

## How it is checked

| Check | Fails on | Where |
| --- | --- | --- |
| Page metadata | Missing or invalid type, a page outside its type's folder, or a status on a convention page | `docs` target and `docs_build` test |
| Sphinx and MyST | Broken documentation links, missing snippets or a page missing from the toctree | `docs` target and `docs_build` test |
| Review | Rules or examples that disagree with their configuration, or a checks table that misstates what a check does | The change that alters the convention, configuration or check |
