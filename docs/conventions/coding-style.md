---
type: convention
---

# Coding style

The C++ style rules for ChessStrategyReviewTool cover naming, formatting, function size and failure
reporting in `src/` and `tests/`. They follow Qt Creator's conventions and Qt's API naming rules,
with the departures listed below. [Qt Creator Coding Style](https://doc.qt.io/qtcreator-extending/coding-style.html)

Two tools check it, each from a config file at the repo root. The config files are the source of truth; where this document and a config file disagree, the config file wins and this document is out of date.

- **clang-tidy** (`.clang-tidy`) checks identifier naming (`readability-identifier-naming`) and function complexity (`readability-function-cognitive-complexity`, `readability-function-size`). It also reports clang's `-Wdocumentation` warnings about doc comments (`clang-diagnostic-documentation`), which belong to the [comments convention](documentation/comments.md). It enables no other checks.
- **clang-format** (`.clang-format`) checks formatting. The file starts from Qt Creator's own `.clang-format`, with the changes listed under [Formatting](#formatting).

Qt-specific linting is a separate tool, clazy, and is not part of this convention. Comments, and doc comments in particular, have a convention of their own: [Comments](documentation/comments.md).

## Naming

| Kind | Rule | Example |
|---|---|---|
| Types (class, struct, enum, alias) | `UpperCamel` | `PositionKey` |
| Functions, methods, signals, slots | `lowerCamel` | `playMove` |
| Locals, parameters, local `const` | `lowerCamel` | `prevState` |
| Private and protected members | `m_lowerCamel` | `m_moveStack` |
| Public struct fields | `lowerCamel`, no prefix | `whiteWins` |
| Enumerators | `UpperCamel` | `WhitePawn` |
| Constants (`constexpr`, `static const`, global) | `UPPER_SNAKE` | `LICHESS_URL` |
| Namespaces | `lower_case` | `csrt::domain` |
| File names | `snake_case` | `board_tblmodel.h` |

Three rules depart from Qt Creator on purpose:

- **Constants are `UPPER_SNAKE`.** This matches Qt Creator's own code (`MODE_WELCOME`) and the project's existing constants. The C++ Core Guidelines advise against it (ES.9).
- **Namespaces are `lower_case`.** These are the existing layer namespaces (`csrt::domain`, `csrt::presentation`).
- **File names are `snake_case`**, with the words separated, rather than Qt Creator's run-together lowercase. They are easier to read, and Google's C++ style guide allows them.

Std-style variable templates ending in `_v` are exempt from the constant rule. They follow the standard library's naming, and clang-tidy's automatic rename misses their uses in template arguments and macros.

Scope is not shown by case: a member and a local are both `lowerCamel` apart from the `m_` prefix. Turn on semantic highlighting in the editor to tell fields and locals apart.

### Rules no tool checks

clang-tidy cannot check these, so they rest on review:

- An accessor has no `get` prefix. It is named after what it returns: `history()`, not `getHistory()`. Calls into third-party APIs keep their own names (`chess::Board::getFen()`).
- A setter is `setX`.
- A boolean accessor whose name is an adjective takes `is` or `has`: `isEmpty()`, `hasMoves()`.
- A file name is `snake_case` with its words separated: `explorer_table_model.h`, not `explorertablemodel.h`.

## Formatting

`.clang-format` starts from Qt Creator's file (4-space indent, 100-column limit, `&` and `*` next to the name) and changes it in these ways:

- `Standard: Latest`, because the project is C++23.
- Namespace bodies are indented.
- Opening braces of functions, classes and structs stay on the line of the declaration.
- When an expression wraps, binary and ternary operators end the line rather than start the next one. Stream chains are the exception: clang-format always puts `<<` at the start of a wrapped line.
- A constructor's initializer list starts with `:` on its own line, one initializer per line, with trailing commas.
- Code never goes past the 100-column limit: `PenaltyExcessCharacter` is raised from Qt Creator's 50, at which clang-format would leave a line a few columns over rather than break it. Comments are not rewrapped (`ReflowComments: false`); `format-check` lists any line over the limit, as the [comments convention](documentation/comments.md) describes.
- When the arguments of a call or the parameters of a declaration don't fit on one line, each goes on its own line:

```cpp
MainWindow::MainWindow(
    presentation::BoardViewModel *boardVM,
    presentation::ExplorerViewModel *explorerVM,
    QWidget *parent)
    : QMainWindow(parent),
      m_container(new QFrame(this)),
      m_boardComponent(new BoardComponent(boardVM, m_container)),
      m_explorerComponent(new ExplorerComponent(explorerVM, m_container)) {
```

## Function complexity

| Limit | Value |
|---|---|
| Cognitive complexity | 15, ignoring macros |
| Lines | 80 |
| Parameters | 5 |
| Nesting depth | 4 |

There is no limit on the number of branches, because it counts every `case` of a Qt model's `data()` switch.

Code under `tests/` has no nesting limit. The limit counts blocks that macros expand to, and Qt Test's `QCOMPARE` and `QTRY_COMPARE` expand to nested blocks: a single `QTRY_COMPARE` at the top of a test function already exceeds it. `tests/.clang-tidy` inherits the root config and turns only that limit off.

Any other function that must exceed a limit carries a `NOLINT` for that check, with the reason in a comment beside it:

```cpp
// <why this function needs the exemption>
// NOLINTNEXTLINE(readability-function-size)
void Foo::bar()
```

## Reporting failures

No tool checks these rules.

- A constructor given invalid input throws `std::invalid_argument`, as `FEN`, `Square` and `UCIMove` do. A caller holding text that may be invalid checks it first where the type offers a check (`Square::isValid()`).
- A function whose failure has a single meaning returns `std::optional<T>`. `positionAfter()` returns no position when the move can't be played from the given position.
- A function whose callers must tell failures apart returns `std::expected<T, E>`, where `E` names each failure, usually as an `enum class`. Don't throw for these failures, and don't return `std::optional` and leave the caller to guess the reason.
- A `switch` that handles every enumerator is still followed by a `throw` or a fallback `return`, never `std::unreachable()`. An out-of-range value then fails visibly instead of being undefined behaviour.

## Running the checks

Run the check targets from a configured build folder or from CLion's target list.

```powershell
cmake --build --preset debug -j 8 --target lint format-check
```

Build the `lint-fix` target to apply clang-tidy fixes such as renames, or the `format` target
to apply clang-format in place. Review the resulting diff before committing.

The targets use the standalone LLVM install (`C:\Program Files\LLVM\bin`) and Python. If a tool is missing, configuring reports it and skips the targets that need it.

The commit that first applied clang-format to the whole codebase is listed in `.git-blame-ignore-revs`. GitHub skips it in blame automatically. To skip it locally as well:

```powershell
git config blame.ignoreRevsFile .git-blame-ignore-revs
```

## CLion setup

- CLion reads `.clang-tidy` by default.
- To format with `.clang-format`, turn on "Read code style from .clang-format files" under **Settings | Editor | Code Style | C/C++**.

## Provenance

The naming rules follow the [Qt Creator Coding Style](https://doc.qt.io/qtcreator-extending/coding-style.html) and Qt's API naming rules, with the departures listed under [Naming](#naming). `.clang-format` is Qt Creator's own file, taken from <https://github.com/qt-creator/qt-creator/blob/master/.clang-format> at commit `1badc9f4a8b367f0c090e508513b59af5c7c157a`, with the changes listed under [Formatting](#formatting).

## How it is checked

| Check | Fails on | Where |
| --- | --- | --- |
| clang-tidy | Any warning, including configured naming, function complexity and doc-comment diagnostics | `lint` target, over translation units in `src/` and `tests/` |
| clang-format | Any file that clang-format would change | `format-check` target, over C++ sources and headers in `src/` and `tests/` |
| `scripts/check-line-length.py` | Warns about lines over 100 columns, including comments. These warnings do not fail the target. | `format-check` target, before clang-format when Python is available |
| Code review | Missing explanations beside `NOLINT` suppressions for [complexity limits](#function-complexity), or violations of [Rules no tool checks](#rules-no-tool-checks) or [Reporting failures](#reporting-failures) | Review of C++ changes |
