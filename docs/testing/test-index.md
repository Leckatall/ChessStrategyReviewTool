---
type: test-index
---

# Test index

Every Qt Test suite in `tests/`, with what each test case checks, its setup and its helpers. The descriptions are the tests' own doc comments (see "Tests" in the [comments convention](../conventions/documentation/comments.md#tests)), so this page changes whenever they do. Suites are grouped by the layer they test, in the order of the [Layering design](../architecture/layering-design.md).

Build and run every suite, or one by its ctest name:

```powershell
cmake --build --preset debug -j 8
ctest --preset debug
ctest --preset debug -R '^test_board$'
```

```{test-index}
```
