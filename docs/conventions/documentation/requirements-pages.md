---
type: convention
---

# Requirements pages

A requirements page answers what a feature must do and how to tell whether it succeeds. Explain
the problem it solves, the behaviour people can observe and where its scope ends. Describe how
the software meets those requirements on the [feature design page](feature-design-pages.md).

## When to write one

Write a requirements page when a feature needs its own statement of what it must do and how to
judge whether it does it. Update that page as the requirements evolve. Use the
[guidance on starting, updating or splitting a page](documentation-conventions.md#new-page-update-or-split)
to decide where a proposed change belongs.

## Where it lives

Keep one current page per feature in `docs/requirements/`. Use the feature name as the title and
its kebab-case slug as the file name. Use the same slug for the feature design page. For example,
`requirements/repertoire-editor.md` and `design/features/repertoire-editor.md` describe the same
feature. Add the page to the Product requirements toctree in `docs/index.md`. Keep any assets in a
sibling folder named after the slug. See [Writing pages](writing-pages.md#images-and-diagrams).

When a change in purpose calls for a replacement requirements page, give it a new slug that
reflects the new purpose. Use that slug for the corresponding feature design page. Keep the
earlier requirements at their original path so existing links still reach that record.

## Front matter and status

Use `type: requirements`. Only the project owner sets `accepted`, `superseded` or `withdrawn`.
From `accepted` onward, add a dated Changes entry whenever a requirement changes meaning. For
the full list of values, see [Requirements statuses](documentation-conventions.md#requirements-statuses).

## Outline

| Heading | Content |
| --- | --- |
| Why this is useful | State the problem and show why solving it matters with a worked example. |
| Requirements | Give each theme a heading and a table with **ID** and **Requirement** columns. State one observable requirement per row. |
| Scope limits | State which related needs are outside the feature's scope. |
| Evidence of success | Say what would show that the feature solves the problem in use. |
| Acceptance criteria | Give scenarios with actions and expected outcomes. List the requirement IDs each criterion covers. A scenario can cover several requirements. |
| Open questions (optional) | Record unresolved questions about behaviour or scope. |
| Changes (once accepted) | Record dated changes of meaning, including the IDs affected and why the change was made. |

## Requirement IDs

Use `FEATURE-THEME-NNN`, as in `REP-LINE-002`.

- `FEATURE` is a short uppercase code for the feature. Use the same code for all IDs on the page
  and choose a code that is unique across requirements pages.
- `THEME` is a short uppercase code for the heading under which the requirement first appears.
  Give distinct themes distinct codes within the page.
- `NNN` is the three-digit number that identifies the requirement within that feature and theme.

The theme is a label assigned when the ID is created. If the requirement later moves to another
theme, keep the full ID. Never reuse or renumber IDs. Gaps are fine.

Keep the ID when a rewording preserves the meaning. When the meaning changes, give the new
requirement a new ID. Keep the retired row with its original wording. In its **Requirement**
cell, append `Superseded by` and the replacement ID, or append `Withdrawn` when the requirement
has no replacement.

When a design page cites a requirement, name its ID and link to the section that holds it.
For example, cite `REP-LINE-002` and link to
[Explore and record decisions](../../requirements/repertoire-editor.md#explore-and-record-decisions).

## What it links to instead of restating

Link to the feature design for how the software works. Keep acceptance criteria on the requirements
page and link to the relevant suite when a reader needs to know what the tests check. See
[One home for each fact](documentation-conventions.md#one-home-for-each-fact) and
[Test index](test-documentation.md#test-index).

## Keeping it current

In each Changes entry, list the affected IDs and explain why the requirements changed. Keep the
full record of agreement and later decisions on the page itself, using its status, stable IDs and
Changes entries to do the work of baselines and change requests.

When the feature's purpose changes, write a replacement page. On the earlier page, record the
replacement's path in `superseded-by` when it takes the `superseded` status.

## How it is checked

| Check | Fails on | Where |
| --- | --- | --- |
| Page type and status | Missing or invalid type or status, a requirements page outside `docs/requirements/`, or invalid replacement metadata | The `docs` target and the `docs_build` test |
| Requirements review | Behaviour that cannot be checked, criteria that omit the IDs they cover, reused or renumbered IDs, or an accepted change of meaning without a dated entry | Review of the requirements page |
