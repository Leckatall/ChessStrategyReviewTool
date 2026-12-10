---
type: convention
---

# Code references

Use `{cref}` to name code in prose. The docs build checks that references resolve across the
site, so a rename fails the build wherever a `{cref}` still names the old target.
[Documentation conventions](documentation-conventions.md)

Stamps and the rule against bare inline code naming project code apply only to pages in
`docs/design/`. Each design page names the code it relies on and stores a stamp for each piece
of code. The stamp is a hash of the code as it was when the page was checked against it. When
the code changes, `docs_refs` fails until someone reviews the page and stamps the code again.
For where `{cref}` is used in architecture, see [Architecture pages](architecture-pages.md).

The tools live in `docs/_ext/code_refs/`: a Sphinx extension that renders references and checks that they resolve, and `scripts/doc-refs.py`, which checks stamps and writes them.

## What a reference can name

A reference names one **target**:

Marker region
: Lines of code between two marker comments, written `path#name`: `src/app/session/session.cpp#clear-arrows-on-new-position` names the lines between `// [docs: clear-arrows-on-new-position]` and `// [/docs: clear-arrows-on-new-position]`. The path is relative to the repository root. Use a marker region when a description relies on part of a function, such as one condition or two lines of a constructor. Name it in kebab case after what it does; the name is unique within its file.

Symbol
: A class, function, signal, variable, enum or enum value in `src/` or `tests/`, named by any trailing part of its qualified name that is unique: `Session::addArrow`, `moveClearsArrows`, `ItemRole::Square`. A trailing argument list is ignored, so `squareOrigin(square)` names `BoardGraphicsView::squareOrigin`. A bare class name means the class; its constructor is `Session::Session`. A name that matches more than one symbol fails, and the message lists the matches, so qualify it until one remains. A symbol stands for all its overloads.

Path
: A file or folder, starting with `src/`, `tests/`, `docs/`, `cmake/` or `scripts/`. It must exist. A path has no stamp: it records where code lives, not what it does.

Symbols are found in an index that a separate Doxygen run builds on every check, with the settings in `docs/Doxyfile.index`. It covers every layer and the tests, documented or not.

## Writing references

There are two forms. Design pages use both to identify code and show which passages rely on it.

**`{cref}`** names code in a sentence and renders as inline code:

```markdown
{cref}`Session::addArrow` refuses an arrow equal to one already drawn.
```

With a title, `` {cref}`title <target>` ``, it renders the title as plain text. Use a title only for prose; when the visible text is code, write the target itself, qualified as far as it needs to be.

**`{depends}`** tags the part of the page that relies on its targets, and renders nothing of its own. It takes one or more targets, separated by spaces. With a body, it tags that body: paragraphs, lists, tables, images, snippets and hand-written code fences.

```markdown
:::{depends} src/app/session/session.cpp#clear-arrows-on-new-position Session::addArrow
The session clears the arrows whenever the position changes. …
:::
```

A `{depends}` body can't contain a heading: MyST would render it as bold text and drop it from the sidebar. To tag a whole section, put an empty `{depends}` directly under its heading. It tags everything up to the next heading of the same or a higher level:

```markdown
## How the board looks

:::{depends} BoardStyle
:::
```

To wrap another fenced directive, such as a note, give the outer fence more colons (`::::{depends}` … `::::`).

Every `literalinclude` is a reference to the marker region it shows, so a snippet needs no tag of its own. Wrap it in a `{depends}` with the text that explains it, so a change to the snippet's code asks for that text to be reviewed too.

## What must be a reference

On a design page, every description of the codebase carries references to what it relies on, including explanations in prose with no code shown. Read the code before referencing it. The stamp records that the page was checked against that code.

On a design page, inline code that names a symbol in the index, or a path starting with one of the folders above, must be a `{cref}`. The docs build fails on bare inline code such as `` `Session` `` there. Inline code that isn't the project's code stays as it is: Qt classes, button labels, resource paths such as `:/chess/w_pawn.svg`, and commands.

## Stamps

A page's stamps are in its front matter, one per target, under the target's full name:

```yaml
---
code-refs:
  csrt::application::Session::addArrow: 1f0c2a9d3b7e
  src/app/session/session.cpp#clear-arrows-on-new-position: 8a41d0c6e2f5
---
```

A stamp is the first 12 hex digits of a SHA-256 of the target's code, with comments and whitespace removed. Reformatting code or rewording its comments keeps the stamp; any other change expires it. A symbol's code is its body, or its whole body for a class or enum. A symbol without a body, such as a signal, uses its declaration. An enum value uses its enum.

A stamp records that the page was checked against the code it references, which is what keeps the docs and the code in sync. So a stamp is approved only after reviewing both the code change that expired it and the documentation that relies on the target: the `{depends}` passages, inline references and snippets that use it. Where they disagree, the prose is changed first. Whoever changes the code does that review and stamps, unless the page and the code can't be reconciled without the owner's decision; then the stamp stays expired, `docs_refs` keeps failing, and the change says why. Stamp only targets you have reviewed. To stamp one target on one page, run:

```powershell
uv run scripts/doc-refs.py stamp docs/design/features/chessboard.md Session::addArrow
```

It writes the stamp and prints the target, the page lines that rely on it and its old and new stamp. Never edit a stamp by hand.

To stamp every missing or expired stamp at once, run:

```powershell
uv run scripts/doc-refs.py stamp --all
```

It lists each target with its page, the page lines that rely on it and its old and new stamp, then writes them all. Run it only after reviewing every target `check` lists. Give a page after `--all` to stamp only that page's targets. It skips references that don't resolve; `check` reports those.

## How it is checked

| Check | Fails on |
| --- | --- |
| `docs` target and `docs_build` test | A reference that names nothing or is ambiguous, a missing path, a malformed `{depends}` or `literalinclude`, bare inline code naming code on a design page, and a stamp that no reference on its page uses |
| `docs_refs` test (`uv run scripts/doc-refs.py check`) | All of the above, and a target on a design page that is unstamped or whose stamp no longer matches its code. Each failure names the target and the page lines that rely on it. |
| The pre-commit hook | The same as `docs_refs`, on the staged files, so no commit holds an expired stamp |
| `docs_refs_selftest` test | The checker's own unit tests |

An expired stamp fails `docs_refs` but not the docs build, so the site still builds while a page waits for review. To review it, read the lines the failure names against the code, change the page if it no longer matches, then stamp the target.

The pre-commit hook is in `scripts/git-hooks/`. Enable it once per clone:

```powershell
git config core.hooksPath scripts/git-hooks
```
