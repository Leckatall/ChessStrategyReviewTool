# Comments

This convention governs the comments in the C++ code of ChessStrategyReviewTool, in `src/` and `tests/`: which comments are doc comments, how they are written, and what they say. Doc comments are read by Doxygen, and the [API reference](../api/app.md) is generated from them through Breathe.

The rules draw on the LLVM Coding Standards (comment the interface, don't restate the name), Pigweed and Zephyr (`@` commands), and Doxygen's own manual.

## Doc comments and plain comments

A **doc comment** tells a caller what a declaration is and how to use it. Every other comment is a plain `//` comment:

- implementation notes inside function bodies;
- section labels;
- notes about known architecture debt, which start with `DEPRECATED`;
- tool markers: `NOLINT`, `[docs: …]` snippet markers;
- commented-out code.

A `DEPRECATED` note is not Doxygen's `@deprecated`, which tells callers to stop using something. When a declaration has both, the `//` note goes first and the doc comment sits directly above the declaration, so the editor's hover shows the doc comment. Simplified from `src/data/persistence/repertoire_service.h`, with a doc comment added:

```cpp
// DEPRECATED: a use case that lives in data; it belongs in app (ADR-0001 debt).
/** The open repertoire, and the list of saved ones to choose from. */
class RepertoireService : public QObject {
```

## What gets a doc comment

- **Every public member** in a layer that has an API reference: classes, structs, functions, constructors, signals and public fields.
- **Private members that aren't obvious**, where the name and signature don't tell a maintainer what the member is for. Private members don't appear in the API reference, but their comments show in the editor's hover and are checked by `-Wdocumentation`.

```{literalinclude} ../../src/app/usecases/explore_position.h
:language: cpp
:start-after: "[docs: comment-private]"
:end-before: "[/docs: comment-private]"
:dedent:
```

- **Every header**, with an `@file` comment saying what the file is for, in place of the `// Created by …` banner. Source files get no file comment: Doxygen reads only headers.

```cpp
/**
 * @file
 * What the header is for, in a sentence or two.
 */
```

## Form

- A doc comment of several lines is a `/** */` block, each inner line starting with ` * `. A one-line doc comment may be `///` or `/** … */`.
- A comment after a field, on the same line, is `///<`.
- Commands start with `@`, never `\`: `@param`, `@returns`, `@p`, `@file`.
- The first sentence is the summary, shown in member lists. Doxygen ends it at the first full stop followed by a space (`JAVADOC_AUTOBRIEF`), so don't write `@brief`, and avoid abbreviations such as "e.g." in the first sentence.
- Refer to a parameter in running text with `@p name`, and to another member by its name with parentheses, `undoMove()`, which Doxygen turns into a link.
- Wrap comments by hand, breaking lines where they read best. clang-format doesn't rewrap comments (`ReflowComments: false`), but a line, comment or code, is at most 100 columns; `format-check` lists every longer line.

## What a doc comment says

Say what the signature can't. Don't restate the name: "Plays the move" adds nothing to `playMove()`. Say instead:

- **range and units:** valid values, whether an index is 0- or 1-based, what a fraction is a fraction of;
- **edge cases:** what happens with no games, an empty list, a position not found;
- **ownership and lifetime:** who owns a pointer, what a reference must outlive;
- **effects:** which signals are emitted and when, whether an argument is read, changed or consumed;
- **failure:** what a `false` or empty return means.

### Parameters and return values

`@param` and `@returns` are optional. Write them when the type doesn't say what is passed or returned: its format, owner, units or valid range, or whether the argument is read, changed or consumed. A `std::string id` doesn't say what the id looks like or whose it is; a `const domain::FEN &fen` already does.

Once one parameter of a function needs `@param`, give every parameter one, so the reference shows a complete list:

```{literalinclude} ../../src/app/ports/opening_explorer.h
:language: cpp
:start-after: "[docs: comment-params]"
:end-before: "[/docs: comment-params]"
:dedent:
```

A return value that signals failure gets `@returns`, saying when it fails and what happens then:

```{literalinclude} ../../src/app/session/session.h
:language: cpp
:start-after: "[docs: comment-returns]"
:end-before: "[/docs: comment-returns]"
:dedent:
```

## How it is checked

| Check | Catches | Where |
|---|---|---|
| Doxygen | A public member without a doc comment, or a function whose parameters are only partly documented with `@param` | The `docs` target and the `docs_build` test fail. The live preview (`scripts/docs-live.ps1`) still builds and lists the warnings. |
| clang `-Wdocumentation` | A `@param` naming a parameter the function doesn't have, and similar mistakes in doc comments | The `lint` target fails, and clangd shows the warning in the editor. |
| Line length | A line over 100 columns, comments included | `format-check` lists it as a warning, without failing. |

Doxygen checks only the layers listed in `INPUT` in `docs/Doxyfile`, today `src/app`. To bring a new layer under the check, write its doc comments, add its folder to `INPUT`, and add a reference page for it under `docs/api/`, listed in the API reference toctree in `docs/index.md`. Private members and `.cpp` files are never checked by Doxygen: their comments are a matter for review.
