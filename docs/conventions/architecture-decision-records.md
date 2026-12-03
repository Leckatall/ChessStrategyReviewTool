# Architecture Decision Records

This convention governs every Architecture Decision Record (ADR) in ChessStrategyReviewTool. ADRs are Writerside topics stored in `Writerside/topics/ADRs/`.
An ADR preserves one architecturally significant decision, proposed or accepted:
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
or accepted together. Unresolved and merely recommended choices are not ADR files; a choice ready for the project owner's review is written as a `proposed` ADR (see [Proposed and rejected ADRs](#proposed-and-rejected-adrs)).

Two choices are one decision only when neither could sensibly be reversed without the other. If one could be undone while the other stands, they are separate ADRs. Two signs that a record bundles more than one decision: its title needs "and" to join separate choices, or one of its alternatives applies to only part of what was decided.

Applying an accepted decision to a new case is not a new decision and gets no ADR. Departing from one is a decision, recorded as an amending or superseding ADR.

An ADR records what was chosen and why. The architecture topics in Writerside, such as Layering design (`Writerside/topics/layering-design.md`), record what exists and how it is designed. Component inventories, per-class responsibilities, signatures, and wiring belong there, because those topics are kept current. An ADR that carries them goes stale, because its body is not revised.

An ADR body is a historical record from the moment the ADR is accepted. Until then, a proposed ADR's body may be revised freely. After acceptance, do not rewrite its decision text to describe a
later choice. Corrections that do not change meaning (typos, broken links, clarifying wording) are
permitted. Record a changed decision in a new amending or superseding ADR. Anything else that needs saying about an ADR after acceptance goes in its `## Amendments` section, which is the only part of an accepted ADR that grows.

Never delete a committed ADR, including one that is badly written or records more than one decision. Replace it through supersession, which keeps its identifier and its links resolvable. The only ADR ever deleted is a proposed one rejected before it was committed (see [Proposed and rejected ADRs](#proposed-and-rejected-adrs)).

The absence of an ADR does not imply that no decision exists. The log can be incomplete.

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

Create the group the first time an ADR is added. Do not give ADR entries a `toc-title` or any other attribute. The entry is part of writing the ADR, not a separate index, and it does not change when the ADR's status changes, including to `rejected`.

A written or changed ADR, and `Writerside/csrt.tree`, must have no errors in Writerside's inspections, which CLion runs on these files.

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

Test each statement: if a rename or refactor that keeps the decision intact would make the statement false, it is design detail and belongs in the Writerside architecture topics. A Decision section that reads as a list of components and what each one does describes a design, not a decision.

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
2. Add a dated entry to the earlier ADR's `## Amendments` section that links the new ADR and states in one sentence what it changes, worded neutrally: "Amended by [ADR-NNNN](NNNN-kebab-case-title.md), which …".
3. Leave the earlier ADR's status and the rest of its body unchanged.

The entry does not say whether the amending ADR is proposed or accepted, and it is not reworded on acceptance; a reader checks the linked ADR's status. While the amending ADR is `proposed`, the part of the earlier decision it changes is open to challenge. If the amending ADR is rejected, the earlier ADR records that (see [Proposed and rejected ADRs](#proposed-and-rejected-adrs)).

To choose between the first two kinds and the third, ask whether the change would be recorded as an ADR if it stood alone. When the central choice itself changes, however slightly, supersede instead of amending.

## Proposed and rejected ADRs

A `proposed` ADR (see [Metadata](#metadata)) is for the project owner to review and correct in the file before setting it to `accepted`. Until then its body may be revised freely; the historical-record rule in [Scope](#scope) applies from acceptance.

A proposed ADR is a steer, not a rule. Implementation may depart from it where that is better, and the departure is a reason to revise the ADR before acceptance, often by adding the better alternative to `## Alternatives considered`.

A proposal the project owner turns down is rejected. `rejected` means the decision was never accepted; it is not deprecation, which withdraws an accepted decision (see [Deprecation](#deprecation)).

- A proposed ADR rejected before it was ever committed is deleted, together with the changes its writing made to other ADRs and to `Writerside/csrt.tree`.
- A committed proposed ADR that is rejected keeps its file, identifier and table-of-contents entry. Apply the rejection as one coordinated change:
  1. Change its `Status` line to `rejected`.
  2. Add a dated entry to its `## Amendments` section giving the reason for the rejection in a sentence.
  3. Leave its `Supersedes` and `Amends` lines, which record what it proposed, and the rest of its body unchanged.
  4. Return each ADR it superseded to `accepted` and remove that ADR's `Superseded by` line. This is a metadata change only; the body is untouched.
  5. Add a dated entry to the `## Amendments` section of each ADR it amended: "[ADR-NNNN](NNNN-kebab-case-title.md) was rejected; this decision is unchanged." Entries are append-only, so the earlier "Amended by" entry stays.

A rejected ADR's identifier is never reused.

## Deprecation

Deprecation applies only to an ADR that was accepted; a proposal turned down before acceptance is rejected instead. Deprecate an ADR when its decision is withdrawn and no ADR replaces it: for example, an amending ADR granted an exemption that no longer exists. Apply it as one coordinated change:

1. Change the ADR's `Status` line to `deprecated`.
2. Add a dated entry to its `## Amendments` section stating why the decision no longer applies.
3. If the ADR amends others, add a dated entry to each of their `## Amendments` sections stating that the amendment is withdrawn.
4. Leave the rest of the body unchanged.

When the withdrawal is itself a significant decision, such as abandoning a rule the codebase was built around, record that decision as a new ADR and supersede instead.

## Provenance

Adapted from the ADR convention in KovaaksStatisticsViewer (`docs/conventions/architecture-decision-records.md`). The rules on scope, decision wording, supersession, amendment, rejection and deprecation are unchanged. The location, file names, metadata format, markup rules and Writerside registration are specific to this project.
