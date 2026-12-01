# Architecture Decision Records

This convention governs every Architecture Decision Record (ADR) in ChessStrategyReviewTool. ADRs are Writerside topics stored in `Writerside/topics/ADRs/`.
An ADR preserves one architecturally significant, accepted decision:
the context that required it, the choice made, credible alternatives actually considered, and the consequences accepted with that choice.

The ADR files are the authoritative decision log. Do not maintain a duplicate index. The Writerside table-of-contents entries required by [Writerside registration](#writerside-registration) are navigation, not an index: they carry no summaries, statuses or dates.

## Scope

Record a decision when it materially affects at least one of:

- major system structure, responsibilities, ownership, or relationships;
- cross-layer or public interfaces;
- persistent data, compatibility, migration, or recovery;
- important quality attributes such as performance, reliability, security, or testability;
- multiple features or implementation stages; or
- a direction that would be costly or risky to reverse.

One file records one decision. Separate independently significant choices even when they were discussed
or accepted together. Proposed, unresolved, and merely recommended choices are not ADR files.

Two choices are one decision only when neither could sensibly be reversed without the other. If one could be undone while the other stands, they are separate ADRs. Two signs that a record bundles more than one decision: its title needs "and" to join separate choices, or one of its alternatives applies to only part of what was decided.

Applying an accepted decision to a new case is not a new decision and gets no ADR. Departing from one is a decision, recorded as an amending or superseding ADR.

An ADR records what was chosen and why. The architecture topics in Writerside, such as Layering design (`Writerside/topics/layering-design.md`), record what exists and how it is designed. Component inventories, per-class responsibilities, signatures, and wiring belong there, because those topics are kept current. An ADR that carries them goes stale, because its body is not revised.

An ADR body is a historical record. After acceptance, do not rewrite its decision text to describe a
later choice. Corrections that do not change meaning (typos, broken links, clarifying wording) are
permitted. Record a changed decision in a new amending or superseding ADR. Anything else that needs saying about an ADR after acceptance goes in its `## Amendments` section, which is the only part of an accepted ADR that grows.

Never delete an ADR, including one that is badly written or records more than one decision. Replace it through supersession, which keeps its identifier and its links resolvable.

The absence of an ADR does not imply that no decision exists. The log can be incomplete, especially
when ADRs are introduced retrospectively.

## Location, names, and identifiers

Store ADRs in `Writerside/topics/ADRs/`, with filenames of the form `NNNN-kebab-case-title.md`, beginning
with `0001`. Use the same identifier in the heading:

```markdown
# ADR-NNNN: Decision title
```

Writerside requires every topic file name to be unique across `Writerside/topics/` and its subfolders, so no topic outside `ADRs/` may use a `NNNN-` file name.

Writerside resolves links to topics by bare file name, wherever the topic sits, and rejects relative paths such as `../layering-design.md`. GitHub resolves the same link relative to the linking file. Links between ADRs therefore work in both, but links between an ADR and a topic outside `ADRs/`, in either direction, work only in Writerside. This is accepted: Writerside is the primary place ADRs are read.

A title names the one choice in a short phrase, about ten words at most, that reads naturally when the ADR is cited in a sentence. It does not list components or say who owns what; that is the Decision's job. A title that needs "and" or a comma-separated list is a sign that the record bundles more than one decision (see [Scope](#scope)).

The next identifier is one greater than the highest identifier among the `NNNN-*.md` files already present in
`Writerside/topics/ADRs/`. Never reuse an identifier. Resolve the next identifier again immediately before writing so
that a stale provisional number cannot be persisted.

Identifiers describe recording order only. They do not assert the chronological order in which the
underlying choices were originally made.

## Metadata

Writerside does not document YAML front matter, so ADR metadata is a Markdown list placed directly under the heading. It renders the same way on GitHub and in Writerside. Every ADR begins with:

```markdown
# ADR-NNNN: Decision title

- **Status:** accepted
- **Date:** YYYY-MM-DD
```

Only `accepted`, `superseded`, and `deprecated` are valid statuses:

- `accepted`: the decision is in force, as qualified by the ADR's `## Amendments` section.
- `superseded`: another ADR has replaced the decision.
- `deprecated`: the decision is withdrawn and nothing replaces it. It is no longer in force at all; the word does not mean "still valid but discouraged".

Write a new ADR only as `accepted`, and only after
the decision maker explicitly confirms the synthesized decision. A status describes the standing of the decision, not the quality of the record, so there is no status for an invalid or poorly written ADR.

`Date` is the date the ADR is recorded, including for ordinary and retrospective ADRs. It is not an
assertion about when the underlying choice was first made.

Add the following lines, in this order, only when they apply. Relationship values are links whose text is the identifier alone:

```markdown
- **Retrospective:** yes
- **Supersedes:** [ADR-NNNN](NNNN-kebab-case-title.md)
- **Superseded by:** [ADR-MMMM](MMMM-kebab-case-title.md)
- **Amends:** [ADR-NNNN](NNNN-kebab-case-title.md)
```

- `Retrospective: yes` means the ADR documents a choice that predates the record. It does not claim
  that the original decision date is known.
- `Supersedes` lists every earlier ADR fully replaced by this ADR, separated by commas.
- `Superseded by` names the accepted ADR that fully replaced this ADR. When the record was split, it names the primary replacement (see [Supersession](#supersession)). It does not change if that ADR is later superseded itself; follow the chain to reach the decision in force.
- `Amends` lists every earlier ADR whose decision this ADR changes in part, separated by commas. Each listed ADR stays `accepted` and carries a matching entry in its `## Amendments` section.

Use zero-padded, four-digit identifiers everywhere.

## Markup

ADRs must read correctly both on GitHub and in Writerside, so they use plain Markdown only: headings, paragraphs, lists, tables, emphasis, inline code, fenced code blocks and links.

- Do not use Writerside-specific markup: no `{...}` attributes (such as `{id="..."}` or `{style="note"}`), no semantic XML elements (such as `<show-structure/>`, `<tabs>` or `<code-block>`), and no admonitions.
- Every link has text. Do not use empty-text links such as `[](0003-example.md)`; Writerside fills in the title, but GitHub shows nothing.
- Cite another ADR by its identifier, as `[ADR-NNNN](NNNN-kebab-case-title.md)`, not by its full title.
- Link to other topics by bare file name, such as `[Layering design](layering-design.md)` or `[its dependency rules](layering-design.md#dependency-rules)`, even though such links do not resolve on GitHub (see [Location, names, and identifiers](#location-names-and-identifiers)).
- Refer to source code with a backticked path, such as `src/app/`, or with an absolute GitHub URL. Relative links from an ADR to source files work on GitHub but not in Writerside.

## Writerside registration

Writerside only builds topics listed in the table of contents. When an ADR is written, add it to the `Architecture decisions` group in `Writerside/csrt.tree`, in identifier order, as a bare topic reference:

```xml
<toc-element toc-title="Architecture decisions">
    <toc-element topic="0001-kebab-case-title.md"/>
</toc-element>
```

Create the group the first time an ADR is added. Do not give ADR entries a `toc-title` or any other attribute. The entry is part of writing the ADR, not a separate index, and it does not change when the ADR's status changes.

A written or changed ADR, and `Writerside/csrt.tree`, must have no errors in Writerside's inspections, which CLion runs on these files.

## Body

Use the following sections in this order:

The first four sections are required, including in retrospective ADRs. `## Links` is optional, and `## Amendments` appears only after acceptance. When no credible alternative
is supported, retain `## Alternatives considered` and state concisely that available evidence does not
preserve any; do not populate it with conjecture.

### `## Context`

Describe the problem, constraints, and forces that made a decision necessary. Clearly distinguish
facts supported by durable evidence from expectations not yet demonstrated, bounded inference, and
unknown history.

State rationale as the project's reasoning. Do not attribute it to a person, such as "the decision maker", or to the discussion that produced the record: the ADR log records the project's decisions, not how they were elicited.

### `## Decision`

State the accepted choice directly and define its material scope. The wording must make clear what the
decision governs and, when needed, what it does not govern.

Open with the choice itself, in full sentences, before any supporting detail. State it as a rule about responsibilities, ownership, layers, or interfaces, at the level a reader needs in order to tell whether a later change honours or breaks the decision. Name a component only where the decision is about that component.

Test each statement: if a rename or refactor that keeps the decision intact would make the statement false, it is design detail and belongs in the Writerside architecture topics. A Decision section that reads as a list of components and what each one does describes a design; the reader should instead be able to finish the sentence "we chose to …" from its opening lines.

### `## Consequences`

Record important positive, negative, and neutral effects. Include meaningful obligations, risks, and
trade-offs without turning the ADR into an implementation plan.

Every decision costs something: added components, indirection, coordination state, or an option closed off. State at least one such cost; a list made only of guarantees is incomplete. Do not record constructor signatures, construction order, or other mechanics of carrying the decision out.

### `## Alternatives considered`

Include only credible alternatives that were actually considered, with concise reasons they were not
selected. Omit unsupported alternative details rather than reconstructing a more complete-looking history.
Rejected alternatives remain in this section; they do not become separate rejected ADRs.

### `## Links`

Include this section only when durable links add useful context, such as related ADRs, Writerside
architecture topics, design documents, or issues.

### `## Amendments`

Never part of a new ADR. Add this section, as the last section, the first time something must be said about the ADR after acceptance. Each entry is a list item that begins with the date it was added:

```markdown
## Amendments

- 2026-12-01: `FooPresenter` is now `BarPresenter`; the exemption is unchanged.
- 2027-02-14: Amended by [ADR-0012](0012-exempt-capture-presenter.md), which exempts the capture presenter from this rule.
```

The section is append-only. Never edit or remove an entry; correct a wrong entry with a later one. Keep each entry to a sentence or two. An entry may qualify the decision or update what it points at, but must never contradict the Decision text. [Amendments](#amendments) defines what an entry may record.

No implementation-evidence section is required. Keep the record lightweight and focused on the
decision.

## Retrospective ADRs

A retrospective ADR records the date it is created. Never estimate the original decision date. Before
writing it, the decision maker must explicitly confirm that the existing choice remains accepted and
is architecturally significant.

Include original rationale, chronology, and alternatives only when supported by durable evidence or
the decision maker's explicit recollection. Current implementation can establish what exists; it does
not by itself establish why the choice was made or that the choice is accepted. Omit unsupported
history rather than presenting conjecture as fact.

## Supersession

Use full supersession only when a newly accepted ADR replaces the complete material decision in an
earlier ADR. Apply the relationship as one coordinated change:

1. Add every fully replaced ADR to the new ADR's `Supersedes` line.
2. Change each replaced ADR's `Status` line to `superseded`.
3. Add a `Superseded by` line to each replaced ADR, linking the new accepted ADR.
4. Leave every replaced ADR's historical body unchanged.

Supersession usually records a changed decision. It is also the way to re-record an unchanged decision whose ADR bundled several choices or was written as a design description. In that case the new ADR's Context states that the decision itself is unchanged and that the earlier record is replaced for form, so a reader does not look for a change of direction. The new ADR carries the current date and `Retrospective: yes`.

When the earlier record is split into several ADRs, record the remaining choices first as ordinary ADRs, then record the primary one, which carries the earlier record's main choice, as the superseding ADR. The primary ADR's `## Links` section names every other ADR from the split, so the complete replacement is reachable from the superseded record through `Superseded by`.

If a new decision changes only part of an earlier ADR, do not mark the earlier ADR as superseded. Amend it.

## Amendments

A reader takes an `accepted` ADR to be in force as its Decision and its `## Amendments` section together state. Everything that changes how an accepted ADR should be read is therefore recorded in that ADR's `## Amendments` section, so that it cannot be missed. There are three kinds of entry.

**A correction of a stale reference.** Something the ADR names was renamed, moved, or removed, or a named exception now conforms to the rule. The entry states the fact and, where one exists, the current name. No new ADR is needed.

**A minor adjustment.** The change is a choice, but it does not itself meet the significance threshold in [Scope](#scope): for example, an exempted class is split in two and both halves keep the exemption for the original reason. The entry states the adjustment in a sentence. No new ADR is needed. An adjustment that needs a paragraph of justification is not minor.

**A pointer to an amending ADR.** The change meets the significance threshold: it carves out a new exception, narrows the decision's scope, or otherwise alters part of it while the central choice stands. Record the change as a new ADR with the full body, and apply the relationship as one coordinated change:

1. Add the earlier ADR to the new ADR's `Amends` line.
2. Add a dated entry to the earlier ADR's `## Amendments` section that links the new ADR and states in one sentence what it changes.
3. Leave the earlier ADR's status and the rest of its body unchanged.

To choose between the first two kinds and the third, ask whether the change would be recorded as an ADR if it stood alone. When the central choice itself changes, however slightly, supersede instead of amending.

## Deprecation

Deprecate an ADR when its decision is withdrawn and no ADR replaces it: for example, an amending ADR granted an exemption that no longer exists. Apply it as one coordinated change:

1. Change the ADR's `Status` line to `deprecated`.
2. Add a dated entry to its `## Amendments` section stating why the decision no longer applies.
3. If the ADR amends others, add a dated entry to each of their `## Amendments` sections stating that the amendment is withdrawn.
4. Leave the rest of the body unchanged.

When the withdrawal is itself a significant decision, such as abandoning a rule the codebase was built around, record that decision as a new ADR and supersede instead.

## Provenance

Adapted from the ADR convention in KovaaksStatisticsViewer (`docs/conventions/architecture-decision-records.md`). The rules on scope, decision wording, supersession, amendment and deprecation are unchanged. The location, file names, metadata format, markup rules and Writerside registration are specific to this project.
