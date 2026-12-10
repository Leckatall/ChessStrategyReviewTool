---
type: convention
---

# Architecture Decision Records

An Architecture Decision Record (ADR) preserves one architecturally significant decision for
ChessStrategyReviewTool, whether proposed or accepted. Record the context that required the
decision, the choice made, the credible alternatives considered and the consequences accepted
with it. For the current structure of the system, see [Architecture pages](architecture-pages.md).

ADRs are documentation pages stored in `docs/adr/`. They put their status in a Markdown metadata
list below the title and omit front matter. The page-type checks skip files matching
`adr/NNNN-*.md` based on their path. [Documentation conventions](documentation-conventions.md)

The ADR files are the authoritative decision log. Do not maintain a duplicate index. The site's table of contents and the table of ADRs on the Architecture decisions page are generated from the ADR files (see [Site registration](#site-registration)). They are navigation, not an index: they carry each ADR's identifier and title only, with no summaries, statuses or dates.

## Scope

Record a decision when it is architecturally significant. It must affect at least one of:

- the system's structure: its layers and components, their responsibilities, ownership, and relationships;
- non-functional characteristics, such as performance, reliability, security, or testability;
- dependencies on libraries, frameworks, or external services;
- interfaces: cross-layer and public interfaces, and published contracts such as a file format; or
- construction techniques: the tools, processes, and methods used to build and test the system.

It must also be costly or risky to reverse, or be visible beyond the code that carries it out.

Do not record:

- design detail that a design or architecture page describes, such as the keys of a file format or the classes behind a feature;
- choices that are cheap to reverse and visible only in the code that makes them;
- experiments, proofs of concept, and temporary workarounds.

One file records one decision. Separate independently significant choices even when they were discussed
or accepted together. Unresolved and merely recommended choices are not ADR files; a choice ready for the project owner's review is written as a `proposed` ADR (see [Proposed and rejected ADRs](#proposed-and-rejected-adrs)).

Two choices are one decision only when neither could sensibly be reversed without the other. If one could be undone while the other stands, they are separate ADRs. Two signs that a record bundles more than one decision: its title needs "and" to join separate choices, or one of its alternatives applies to only part of what was decided.

Applying an accepted decision to a new case is not a new decision and gets no ADR. Departing from one is a decision, recorded as an amending or superseding ADR.

An ADR records what was chosen and why. The architecture pages, such as Layering design (`docs/architecture/layering-design.md`), record what exists and how it is designed. Component inventories, per-class responsibilities, signatures, and wiring belong there, because those pages are kept current. An ADR that carries them goes stale, because its body is not revised.

An ADR body is a historical record from the moment the ADR is accepted. Until then, a proposed ADR's body may be revised freely. After acceptance, do not rewrite its decision text to describe a
later choice. Corrections that do not change meaning (typos, broken links, clarifying wording) are
permitted. Record a changed decision in a new amending or superseding ADR. Anything else that needs saying about an ADR after acceptance goes in its `## Amendments` section, which is the only part of an accepted ADR that grows.

Never delete a committed ADR, including one that is badly written or records more than one decision. Replace it through supersession, which keeps its identifier and its links resolvable. The only ADR ever deleted is a proposed one rejected before it was committed (see [Proposed and rejected ADRs](#proposed-and-rejected-adrs)).

The absence of an ADR does not imply that no decision exists. The log can be incomplete.

## Location, names, and identifiers

Store ADRs in `docs/adr/`, with filenames of the form `NNNN-kebab-case-title.md`, beginning
with `0001`. Use the same identifier in the heading:

```markdown
# ADR-NNNN: Decision title
```

File names of the form `NNNN-*.md` are reserved for ADRs: no other page uses one.

A title names the one choice in a short phrase, about ten words at most, that reads naturally when the ADR is cited in a sentence. It does not list components or say who owns what; that is the Decision's job. A title that needs "and" or a comma-separated list is a sign that the record bundles more than one decision (see [Scope](#scope)).

The next identifier is one greater than the highest identifier among the `NNNN-*.md` files already present in
`docs/adr/`. Never reuse an identifier. Resolve the next identifier again immediately before writing so
that a stale provisional number cannot be persisted.

Identifiers describe recording order only. They do not assert the chronological order in which the
underlying choices were originally made.

## Metadata

ADR metadata is a Markdown list placed directly under the heading, not YAML front matter, so it renders the same way on GitHub and on the documentation site. Every ADR begins with:

```markdown
# ADR-NNNN: Decision title

- **Status:** proposed
- **Date:** YYYY-MM-DD
```

Only `proposed`, `accepted`, `rejected`, `superseded`, and `deprecated` are valid statuses:

- `proposed`: the decision is put forward for the project owner's review. It steers implementation but is not yet in force (see [Proposed and rejected ADRs](#proposed-and-rejected-adrs)).
- `accepted`: the decision is in force, as qualified by the ADR's `## Amendments` section.
- `rejected`: the project owner turned the proposal down. The decision was never accepted (see [Proposed and rejected ADRs](#proposed-and-rejected-adrs)).
- `superseded`: another ADR has replaced the decision, or proposes to replace it (see [Supersession](#supersession)).
- `deprecated`: the decision was accepted, is now withdrawn, and nothing replaces it. It is no longer in force at all; the word does not mean "still valid but discouraged".

A new ADR is written as `proposed`. Only the project owner sets `accepted` or `rejected`. A status describes the standing of the decision, not the quality of the record, so there is no status for an invalid or poorly written ADR.

`Date` is the date the ADR is written, and it does not change with the ADR's status. It is not an
assertion about when the underlying choice was first made.

Add the following lines, in this order, only when they apply. Relationship values are links whose text is the identifier alone:

```markdown
- **Supersedes:** [ADR-NNNN](NNNN-kebab-case-title.md)
- **Superseded by:** [ADR-MMMM](MMMM-kebab-case-title.md)
- **Amends:** [ADR-NNNN](NNNN-kebab-case-title.md)
```

- `Supersedes` lists every earlier ADR fully replaced by this ADR, separated by commas.
- `Superseded by` names the ADR that fully replaced this ADR, or that proposes to replace it. When the record was split, it names the primary replacement (see [Supersession](#supersession)). It does not change if that ADR is later superseded itself; follow the chain to reach the decision in force.
- `Amends` lists every earlier ADR whose decision this ADR changes in part, separated by commas. Each listed ADR stays `accepted` and carries a matching entry in its `## Amendments` section.

Use zero-padded, four-digit identifiers everywhere.

## Markup

ADRs must read correctly both on GitHub and on the documentation site, so they use plain Markdown only: headings, paragraphs, lists, tables, emphasis, inline code, fenced code blocks and links.

- Do not use MyST-specific markup: no directives (fenced blocks such as `{literalinclude}` or `{note}`), roles, `(label)=` targets or `:::` blocks.
- Every link has text. Do not use empty-text links such as `[](0003-example.md)`; the site fills in the title, but GitHub shows nothing.
- Cite another ADR by its identifier, as `[ADR-NNNN](NNNN-kebab-case-title.md)`, not by its full title.
- Link to other pages by their path relative to the ADR, such as `[Layering design](../architecture/layering-design.md)`. Link to a section with its GitHub-style heading anchor: the heading in lower case, punctuation removed and spaces replaced by hyphens, such as `[its dependency rules](../architecture/layering-design.md#dependency-rules)`. These links resolve both on GitHub and on the site.
- Refer to source code with a backticked path, such as `src/app/`, or with an absolute GitHub URL.

## Site registration

The ADRs appear in the site's table of contents under Architecture › ADRs: the hidden table of contents in `docs/architecture/architecture-decisions.md` lists every file in `docs/adr/` by a glob, in file-name order, which is identifier order. The same page's table of ADRs comes from the `{adr-table}` directive (`docs/_ext/adr_table.py`), which reads each ADR's identifier and title from its `# ADR-NNNN: Decision title` heading; a file in `docs/adr/` named `NNNN-*.md` whose first line is not such a heading fails the docs build. Writing an ADR therefore needs no registration step, and nothing changes when an ADR's status changes, including to `rejected`.

A written or changed ADR must build without warnings: run `cmake --build --preset debug --target docs`, which fails on any warning, such as a link or anchor that does not resolve.

## Body

Use the following sections in this order:

The first four sections are required. `## Links` is optional, and `## Amendments` appears only once something must be said about the ADR after it is written. When no credible alternative
is supported, retain `## Alternatives considered` and state concisely that available evidence does not
preserve any; do not populate it with conjecture.

### `## Context`

Describe the problem, constraints, and forces that made a decision necessary. Clearly distinguish
facts supported by durable evidence from expectations not yet demonstrated, bounded inference, and
unknown history.

State rationale as the project's reasoning. Do not attribute it to a person, whether as "the decision maker", "the developer", "the project owner", "you" or "your account", or to the discussion that produced the record: the ADR log records the project's decisions, not how they were elicited.

Code establishes what exists, never why it was chosen. Take rationale and alternatives only from durable records, such as earlier ADRs, design documents, issues and commit messages, or from the project owner, never from conjecture; omit what no such source supports. Design documents are a valid source for alternatives that were considered, but not for architecture facts: they may describe a design that was never built or has since changed.

### `## Decision`

State the choice directly and define its material scope. The wording must make clear what the
decision governs. Name an exclusion only where a reader would otherwise reasonably assume the decision covers it.

Open with the choice itself, in full sentences, before any supporting detail. State it as a rule about responsibilities, ownership, layers, or interfaces, at the level a reader needs in order to tell whether a later change honours or breaks the decision. Name a component only where the decision is about that component.

Test each statement: if a rename or refactor that keeps the decision intact would make the statement false, it is design detail and belongs in the architecture pages. A Decision section that reads as a list of components and what each one does describes a design, not a decision.

### `## Consequences`

Record important positive, negative, and neutral effects. Include meaningful obligations, risks, and
trade-offs without turning the ADR into an implementation plan.

Every decision costs something: added components, indirection, coordination state, or an option closed off. State at least one such cost; a list made only of guarantees is incomplete. Do not record constructor signatures, construction order, or other mechanics of carrying the decision out.

### `## Alternatives considered`

Include only credible alternatives that were actually considered, with concise reasons they were not
selected. Omit unsupported alternative details rather than reconstructing a more complete-looking history.
Rejected alternatives remain in this section; they do not become separate rejected ADRs.

### `## Links`

Include this section only when durable links add useful context, such as related ADRs, architecture
pages, design documents, or issues.

### `## Amendments`

Never part of a new ADR. Add this section, as the last section, the first time something must be said about the ADR after it is written, such as a correction after acceptance or the reason for a rejection. While an ADR is `proposed`, revise its body instead. Each entry is a list item that begins with the date it was added:

```markdown
## Amendments

- 2026-12-01: `FooPresenter` is now `BarPresenter`; the exemption is unchanged.
- 2027-02-14: Amended by [ADR-0012](0012-exempt-capture-presenter.md), which exempts the capture presenter from this rule.
```

The section is append-only. Never edit or remove an entry; correct a wrong entry with a later one. Keep each entry to a sentence or two. An entry may qualify the decision or update what it points at, but must never contradict the Decision text. [Amendments](#amendments) defines what an entry may record.

No implementation-evidence section is required. Keep the record lightweight and focused on the
decision.

## Supersession

Use full supersession only when a new ADR replaces the complete material decision in an
earlier ADR. Apply the relationship as one coordinated change when the new ADR is written:

1. Add every fully replaced ADR to the new ADR's `Supersedes` line.
2. Change each replaced ADR's `Status` line to `superseded`.
3. Add a `Superseded by` line to each replaced ADR, linking the new ADR.
4. Leave every replaced ADR's historical body unchanged.

The replaced ADR is marked straight away, while the new ADR is still `proposed`. A superseded ADR whose replacement is `proposed` is open to challenge, and the proposed ADR is the preferred direction. Accepting the replacement is then a one-line change to its own status. If the replacement is rejected instead, the replaced ADR is restored (see [Proposed and rejected ADRs](#proposed-and-rejected-adrs)).

Supersession usually records a changed decision. It is also the way to re-record an unchanged decision whose ADR bundled several choices or was written as a design description. In that case the new ADR's Context states that the decision itself is unchanged and that the earlier record is replaced for form, so a reader does not look for a change of direction. The new ADR carries the current date.

When the earlier record is split into several ADRs, record the remaining choices first as ordinary ADRs, then record the primary one, which carries the earlier record's main choice, as the superseding ADR. The primary ADR's `## Links` section names every other ADR from the split, so the complete replacement is reachable from the superseded record through `Superseded by`.

If a new decision changes only part of an earlier ADR, do not mark the earlier ADR as superseded. Amend it.

## Amendments

A reader takes an `accepted` ADR to be in force as its Decision and its `## Amendments` section together state. Everything that changes how an accepted ADR should be read is therefore recorded in that ADR's `## Amendments` section, so that it cannot be missed. There are three kinds of entry.

**A correction of a stale reference.** Something the ADR names was renamed, moved, or removed, or a named exception now conforms to the rule. The entry states the fact and, where one exists, the current name. No new ADR is needed.

**A minor adjustment.** The change is a choice, but it does not itself meet the significance threshold in [Scope](#scope): for example, an exempted class is split in two and both halves keep the exemption for the original reason. The entry states the adjustment in a sentence. No new ADR is needed. An adjustment that needs a paragraph of justification is not minor.

**A pointer to an amending ADR.** The change meets the significance threshold: it carves out a new exception, narrows the decision's scope, or otherwise alters part of it while the central choice stands. Record the change as a new ADR with the full body, written as `proposed`, and apply the relationship as one coordinated change:

1. Add the earlier ADR to the new ADR's `Amends` line.
2. Add a dated entry to the earlier ADR's `## Amendments` section that links the new ADR and states in one sentence what it changes, worded neutrally: `Amended by [ADR-NNNN](NNNN-kebab-case-title.md), which …`.
3. Leave the earlier ADR's status and the rest of its body unchanged.

The entry does not say whether the amending ADR is proposed or accepted, and it is not reworded on acceptance; a reader checks the linked ADR's status. While the amending ADR is `proposed`, the part of the earlier decision it changes is open to challenge. If the amending ADR is rejected, the earlier ADR records that (see [Proposed and rejected ADRs](#proposed-and-rejected-adrs)).

To choose between the first two kinds and the third, ask whether the change would be recorded as an ADR if it stood alone. When the central choice itself changes, however slightly, supersede instead of amending.

## Proposed and rejected ADRs

A `proposed` ADR (see [Metadata](#metadata)) is for the project owner to review and correct in the file before setting it to `accepted`. Until then its body may be revised freely; the historical-record rule in [Scope](#scope) applies from acceptance.

A proposed ADR is a steer, not a rule. Implementation may depart from it where that is better, and the departure is a reason to revise the ADR before acceptance, often by adding the better alternative to `## Alternatives considered`.

A proposal the project owner turns down is rejected. `rejected` means the decision was never accepted; it is not deprecation, which withdraws an accepted decision (see [Deprecation](#deprecation)).

- A proposed ADR rejected before it was ever committed is deleted, together with the changes its writing made to other ADRs.
- A committed proposed ADR that is rejected keeps its file and identifier. Apply the rejection as one coordinated change:
  1. Change its `Status` line to `rejected`.
  2. Add a dated entry to its `## Amendments` section giving the reason for the rejection in a sentence.
  3. Leave its `Supersedes` and `Amends` lines, which record what it proposed, and the rest of its body unchanged.
  4. Return each ADR it superseded to `accepted` and remove that ADR's `Superseded by` line. This is a metadata change only; the body is untouched.
  5. Add a dated entry to the `## Amendments` section of each ADR it amended: `[ADR-NNNN](NNNN-kebab-case-title.md) was rejected; this decision is unchanged.` Entries are append-only, so the earlier "Amended by" entry stays.

A rejected ADR's identifier is never reused.

## Deprecation

Deprecation applies only to an ADR that was accepted; a proposal turned down before acceptance is rejected instead. Deprecate an ADR when its decision is withdrawn and no ADR replaces it: for example, an amending ADR granted an exemption that no longer exists. Apply it as one coordinated change:

1. Change the ADR's `Status` line to `deprecated`.
2. Add a dated entry to its `## Amendments` section stating why the decision no longer applies.
3. If the ADR amends others, add a dated entry to each of their `## Amendments` sections stating that the amendment is withdrawn.
4. Leave the rest of the body unchanged.

When the withdrawal is itself a significant decision, such as abandoning a rule the codebase was built around, record that decision as a new ADR and supersede instead.
