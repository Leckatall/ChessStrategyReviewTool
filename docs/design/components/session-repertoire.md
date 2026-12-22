---
type: component-design
status: built
code-refs:
  csrt::application::ManageRepertoireFile: f6672f762ee5
  csrt::application::ManageRepertoireFile::ManageRepertoireFile: 76fd0b951349
  csrt::application::ManageRepertoireFile::stateChanged: c885a98840fd
  csrt::application::RepertoireRepository: c33d52254ad8
  csrt::application::SessionRepertoire: ffa6ed55e75d
  csrt::application::SessionRepertoire::changed: 2d00bb3f0848
  csrt::application::SessionRepertoire::close: 0929b2b553b8
  csrt::application::SessionRepertoire::create: 9d085bd35760
  csrt::application::SessionRepertoire::install: 02ee515f35b6
  csrt::application::SessionRepertoire::saveAs: 3f1f6870de63
  csrt::application::SessionRepertoire::submit: df3663350b1b
  csrt::root::CompositionRoot::CompositionRoot: 69f6ff39b953
  csrt::test::openUnsaved: 75b68c577f10
---

# SessionRepertoire

The app-layer {cref}`SessionRepertoire` owns the {term}`working copy` and writes it to disk.
The [repertoire editor](../features/repertoire-editor.md#how-a-file-becomes-active) decides
when to replace it. The [board session](session.md) keeps navigation separate.

## State and invariants

:::{depends} SessionRepertoire SessionRepertoire::install SessionRepertoire::submit SessionRepertoire::saveAs SessionRepertoire::close
The owner starts closed at revision zero. While closed it holds no repertoire, the active path
is empty and the unsaved flag is clear. While open, the path identifies the file last opened
or successfully written. Installing a repertoire or successfully writing the working copy
clears the unsaved flag. A failed write of a changed candidate sets it, even if the candidate
restores the last saved contents.
:::

## Operations and notifications

:::{depends} SessionRepertoire::install SessionRepertoire::create SessionRepertoire::saveAs SessionRepertoire::submit SessionRepertoire::close
Each operation that changes the working copy advances the revision and emits
{cref}`SessionRepertoire::changed` once before returning. By then any write has finished and
listeners can read the final repertoire, path, flag and revision. Installing the same value
again or saving a clean copy to its current path still advances the revision.

| Operation | Effect |
| --- | --- |
| {cref}`SessionRepertoire::install` | Takes a loaded repertoire and its path, clears the unsaved flag and announces the change without writing. |
| {cref}`SessionRepertoire::create` | Writes the supplied repertoire first and installs it only on success. |
| {cref}`SessionRepertoire::saveAs` | Writes the complete open copy. On success it adopts the destination path and clears the unsaved flag. |
| {cref}`SessionRepertoire::submit` | Compares a complete candidate with the open copy. An equal candidate causes no write, state change or signal. Otherwise the owner tries to write it to the active path, then adopts it even if the write failed. |
| {cref}`SessionRepertoire::close` | Releases the repertoire and clears the path and flag. Does nothing if already closed. |

Both submission and **Save As** require an open copy.
:::

## Collaborators

:::{depends} CompositionRoot::CompositionRoot ManageRepertoireFile::ManageRepertoireFile
The composition root gives the same {cref}`RepertoireRepository` to the owner for writes and
to {cref}`ManageRepertoireFile` for reads. This use case is the owner's only production
caller. It relays changes through {cref}`ManageRepertoireFile::stateChanged`.

Only tests call {cref}`SessionRepertoire::submit` today, for example when {cref}`openUnsaved`
sets up unsaved changes. The [planned editing use case](../features/repertoire-editor.md#editing-commands)
will submit candidates when the player edits the repertoire. See the
[SessionRepertoire API](../../api/app/session-repertoire.md) for the interface and
[ADR-0003](../../adr/0003-one-source-of-truth-for-every-piece-of-shared-state.md) for the
ownership rule.
:::

## Failure behaviour

:::{depends} SessionRepertoire::create SessionRepertoire::saveAs SessionRepertoire::submit
All three writes return the repository error to the caller on failure. Failed creation and
**Save As** leave the previous state and revision intact and emit nothing. A failed submission
keeps the changed candidate in memory, marks it unsaved and announces that state. The next
changed candidate or **Save As** writes the whole repertoire. Success clears the flag.
:::

## Tests

See {ref}`TestSessionRepertoire <test-index-testsessionrepertoire>` for state transitions and
{ref}`TestNavigationWithRepertoire <test-index-testnavigationwithrepertoire>` for the boundary
between navigation and the working copy.
