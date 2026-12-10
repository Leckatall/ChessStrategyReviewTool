---
type: convention
---

# Comments

This convention governs the comments in the C++ code of ChessStrategyReviewTool, in `src/` and `tests/`: which comments are doc comments, how they are written, and what they say. Doc comments are read by Doxygen, and the [API reference](../../api/app.md) is generated from them through Breathe.

The rules draw on the LLVM Coding Standards (comment the interface, don't restate the name), Pigweed and Zephyr (`@` commands), and Doxygen's own manual.

## Doc comments and plain comments

A **doc comment** tells a caller what a declaration is and how to use it. Every other comment is a plain `//` comment:

- implementation notes inside function bodies;
- section labels;
- notes about known architecture debt, which start with `DEPRECATED`;
- tool markers: `NOLINT`, `[docs: …]` snippet markers;
- commented-out code.

A `DEPRECATED` note is not Doxygen's `@deprecated`, which tells callers to stop using something. When a declaration has both, the `//` note goes first and the doc comment sits directly above the declaration, so the editor's hover shows the doc comment:

```cpp
// DEPRECATED: declared outside namespace csrt::data.
/** Reads environment settings from the given file. */
inline QMap<QString, QString> loadEnv(const QString &filePath) {
```

## What gets a doc comment

- **Every public member** in a layer that has an API reference: classes, structs, functions, constructors, signals and public fields.
- **Private members that aren't obvious**, where the name and signature don't tell a maintainer what the member is for. Private members don't appear in the API reference, but their comments show in the editor's hover and are checked by `-Wdocumentation`.

```{literalinclude} ../../../src/app/session/explorer_session.h
:language: cpp
:start-after: "[docs: comment-private]"
:end-before: "[/docs: comment-private]"
:dedent:
```

- **Every header**, with an `@file` comment saying what the file is for, in place of the `// Created by …` banner. Source files in `src/` get no file comment: the API reference reads only headers. Test sources do get one (see [Tests](#tests)).
- **Everything in `tests/`**, public or private, as [Tests](#tests) describes.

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

```{literalinclude} ../../../src/app/ports/opening_explorer.h
:language: cpp
:start-after: "[docs: comment-params]"
:end-before: "[/docs: comment-params]"
:dedent:
```

A return value that signals failure gets `@returns`, saying when it fails and what happens then:

```{literalinclude} ../../../src/app/session/session.h
:language: cpp
:start-after: "[docs: comment-returns]"
:end-before: "[/docs: comment-returns]"
:dedent:
```

## Tests

A test's doc comment is the record of what the test checks: it sits beside the test, so the two change together. Everything in `tests/` gets a doc comment, public or private: test classes, test cases, the Qt Test hook slots, fixture fields, helpers and constants. Where a design page also describes a test, the comment is the source of truth.

The [Test index](../../testing/test-index.md) is generated from these comments. Each suite gets a table of its test cases and what each one checks. Its hooks and fields go under "Setup", and everything else in the file under "Helpers". Support code goes under "Test support". Each comment is shown whole in a table cell, away from the code, so write it to read well on its own. The page shows a name as code when it looks like code: a qualified name, a call such as `explore()`, an `m_` field, or a camel-case class name that Doxygen recognises. A plain word such as "FEN" stays text, even when it names a class.

- **Test case:** one sentence stating the behaviour the test checks, as a fact rather than "Tests that…". Add a second sentence only for setup that matters and that the name doesn't show. The comment goes on the definition, directly above the body, and the declaration in the test class stays bare, so the class reads as a list of the cases.

```cpp
/** An illegal move is refused, and no signal is emitted. */
void TestPlayOnBoard::rejectIllegalMove() {
```

- **Test class:** the class or feature under test, and any setup its cases share, such as a real session or offscreen widgets.
- **Qt Test hook slots** (`initTestCase()`, `init()`, `cleanup()`, `cleanupTestCase()`): what they set up or tear down, on their definitions.
- **Fixture fields**, in a test class or a fixture struct: what each holds and who owns it, with `///<` on the field's line, or `///` above the field when the comment doesn't fit beside it.
- **Helpers**, in an anonymous namespace or private to a test class: what they build or return. A private helper of a test class is commented on its definition, like the test cases.
- **Constants:** each one separately, even when the comment can only be as plain as "The e2 square." Don't share one comment between several members with a Doxygen member group (`@{ … @}`): a comment per member shows when the same helper or constant is defined in several files.
- **Support code** in `tests/support/`, shared by several tests: the rules for public members above, in the header, where its callers read it.
- **Files:** every test source and support header starts with an `@file` comment. A test source's says which class it tests, plus anything about the setup that the whole file shares.

The namespace `csrt::test` has its doc comment in `tests/support/positions.h`. Without it, Doxygen wouldn't check the free functions of a header that lacks an `@file` comment.

## How it is checked

| Check | Catches | Where |
|---|---|---|
| Doxygen | A public member without a doc comment, or a function whose parameters are only partly documented with `@param` | The `docs` target and the `docs_build` test fail. The live preview (`scripts/docs-live.ps1`) still builds and lists the warnings. |
| clang `-Wdocumentation` | A `@param` naming a parameter the function doesn't have, and similar mistakes in doc comments | The `lint` target fails, and clangd shows the warning in the editor. |
| Doxygen, over `tests/` | Anything in `tests/` without a doc comment: a class, test case, hook slot, field, helper or constant, private or in an anonymous namespace | The `test-comments` target and the `docs_test_comments` test fail. They run Doxygen with `docs/Doxyfile.tests`, and are not defined when Doxygen isn't on `PATH`. |
| The test index | A test class, test case, hook, field or helper without a doc comment, a test source with no `create_test()` in `tests/CMakeLists.txt`, or a test outside a layer folder of `tests/` | The `docs` target and the `docs_build` test fail. The live preview still builds and lists the warnings. |
| Line length | A line over 100 columns, comments included | `format-check` lists it as a warning, without failing. |

Doxygen checks only the layers listed in `INPUT` in `docs/Doxyfile`, today `src/domain` and `src/app`. To bring a new layer under the check, write its doc comments, add its folder to `INPUT`, and add its API reference: a layer page under `docs/api/`, listed in the API reference toctree in `docs/index.md`, and one page per header under `docs/api/<layer>/`, titled with the header's class and listed in the layer page's toctree, as for the existing layers. A new header in a covered layer needs its page too; nothing checks for a missing one yet. In `src/`, private members and `.cpp` files are never checked by Doxygen: their comments are a matter for review. In `tests/`, `docs/Doxyfile.tests` checks every header and source, private members and anonymous namespaces included, so a new test file is checked from the start.
