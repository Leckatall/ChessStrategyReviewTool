---
type: convention
---

# Test documentation

The test strategy says what each layer should verify and when a behaviour warrants tests across
layers. The Test index lists the suites and describes what each case checks, using the tests'
doc comments. See [Comments on tests](comments.md#tests).

## Test strategy

### When to write one

Write one strategy for the project to guide decisions about which layer checks a behaviour and
when there is a reason to check it in more than one layer. Use the [Test index](#test-index) to
find the suites and cases that already exist.

### Where it lives

Use `docs/testing/strategy.md` with the title **Test strategy**. Add it to the toctree in
`docs/index.md` before the Test index. Keep any assets in `docs/testing/strategy/`. See the
[rules for assets](writing-pages.md#images-and-diagrams).

### Front matter and status

Use `type: test-strategy`. See the [front matter rules](documentation-conventions.md#front-matter-and-statuses).

### Outline

| Heading | Content |
| --- | --- |
| Responsibilities by layer | For each layer, state what its tests assert and which assertions are the responsibility of another layer. |
| Deliberate repetition | Explain when a test repeats a lower-layer scenario to check its own layer's contract. Say how the test's comment identifies the additional guarantee it checks. |
| Test setup | Say when to use fakes and when to exercise a real session. |
| Deliberate gaps | Record what the tests deliberately leave unchecked and why. |

### What it links to instead of restating

Use the [Layering design](../../architecture/layering-design.md) for layer boundaries and the
[Test index](../../testing/test-index.md) for existing suites and their cases. Link to the
[rules for test comments](comments.md#tests) when discussing how tests describe their assertions.

### Keeping it current

Update the strategy when a layer's testing responsibilities change, when the policy for using
fakes or a real session changes, or when coverage is deliberately repeated or left out. Record
the reason beside the guidance it affects so it can inform the next decision about where to test.

### How it is checked

| Check | Fails on | Where |
| --- | --- | --- |
| Page type | Missing or invalid front matter, a status on the page, or a test strategy outside `docs/testing/` | The `docs` target and the `docs_build` test |
| Strategy review | Unclear responsibilities between layers or a deliberate exception without a reason | Review of the strategy |

## Test index

### When to write one

Maintain a single [Test index](../../testing/test-index.md) for the project. Use it to find a suite,
see what its cases check and find the CTest name for running it.

### Where it lives

Keep `docs/testing/test-index.md` with the title **Test index** and its Test index toctree entry in
`docs/index.md`. Keep any page assets in `docs/testing/test-index/`. See the
[rules for assets](writing-pages.md#images-and-diagrams).

### Front matter and status

Use `type: test-index`. See the [front matter rules](documentation-conventions.md#front-matter-and-statuses).

### Outline

Open with a short description and commands for running all suites or a single suite by its CTest
name. Use the `{test-index}` directive to generate the rest of the page from the tests' doc
comments and the CTest registrations in `tests/CMakeLists.txt`.

| Section | Content |
| --- | --- |
| Layers and suites | Suites grouped by layer, with each suite's source, its CTest name and the comment for each test case. Setup lists the hooks and fixture fields, and Helpers lists the suite's helpers. |
| Test support | Shared support code, its documented members and the suites that use it. |

### What it links to instead of restating

The index links suites to the support they use and lists the suites that use each support entry.
When another page refers to what a suite checks, link to the suite with `{ref}` and its
`test-index-…` label so its cases are described in one place.

```markdown
{ref}`TestBoard <test-index-testboard>`
```

### Keeping it current

Add the suite's source under its layer in `tests/` and register it with `create_test()` in
`tests/CMakeLists.txt`. That call creates the Qt Test executable and registers it with CTest.
Write or update the test's doc comment alongside its code. The directive picks up new suites,
cases and changes to comments automatically. See [Comments on tests](comments.md#tests).

### How it is checked

| Check | Fails on | Where |
| --- | --- | --- |
| Page type | Missing or invalid front matter, a status on the page, or a test index outside `docs/testing/` | The `docs` target and the `docs_build` test |
| `{test-index}` | A missing doc comment on an indexed item, a suite source with no `create_test()` registration, or a test outside a layer folder under `tests/` | The `docs` target and the `docs_build` test |
