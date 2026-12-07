from code_refs.pages import scan_page, split_title

from .fixture import RepoTestCase

PAGE = """\
---
code-refs:
  demo::gui::Widget::size: 0123456789ab
---
# Widget

Plain {cref}`Widget::size` and titled {cref}`the clamp <src/demo/widget.cpp#clamp-width>`,
then on the next line {cref}`src/demo/`.

:::{depends} Widget::resize Widget::changed
Resizing announces the change.

A second paragraph, `Widget`.
:::

## Sizes

:::{depends} Widget::size
:::

The whole section relies on the size.

### Detail

Still in the section.

## Elsewhere

```{literalinclude} ../../src/demo/widget.cpp
:language: cpp
:start-after: "[docs: clamp-width]"
:end-before: "[/docs: clamp-width]"
```

:::{note}
A note naming {cref}`Gadget`.
:::

```cpp
int notInline = `Widget`;
```

| Case | Test |
| --- | --- |
| Starts empty | `widgetStartsEmpty` |
"""


class ScanPageTest(RepoTestCase):
    def scan(self, text):
        path = self.write("docs/design/scanned.md", text)
        return scan_page(path, self.root)

    def uses(self, page):
        return [(use.target, use.form, use.first, use.last) for use in page.uses]

    def test_finds_every_form_with_its_lines(self):
        page = self.scan(PAGE)
        self.assertEqual(page.problems, [])
        self.assertEqual(page.stamps, {"demo::gui::Widget::size": "0123456789ab"})
        self.assertEqual(
            self.uses(page),
            [
                ("Widget::size", "cref", 7, 7),
                ("src/demo/widget.cpp#clamp-width", "cref", 7, 7),
                ("src/demo/", "cref", 8, 8),
                ("Widget::resize", "depends", 10, 14),
                ("Widget::changed", "depends", 10, 14),
                # To the line before "## Elsewhere": "### Detail" is inside the section.
                ("Widget::size", "section", 16, 26),
                ("src/demo/widget.cpp#clamp-width", "literalinclude", 29, 33),
                ("Gadget", "cref", 36, 36),
            ],
        )

    def test_collects_bare_inline_code_but_not_fenced_code(self):
        page = self.scan(PAGE)
        self.assertEqual([(code.text, code.line) for code in page.inline_code],
                         [("Widget", 13), ("widgetStartsEmpty", 45)])

    def test_section_tag_must_follow_a_heading(self):
        page = self.scan("# Page\n\nText.\n\n:::{depends} Widget::size\n:::\n")
        self.assertEqual(page.uses, [])
        self.assertEqual(len(page.problems), 1)
        self.assertIn("directly follow", page.problems[0][1])

    def test_section_tag_at_the_end_runs_to_the_last_line(self):
        page = self.scan("# Page\n\n## Last\n\n:::{depends} Widget::size\n:::\n\nText.\n")
        self.assertEqual(self.uses(page), [("Widget::size", "section", 3, 8)])

    def test_heading_inside_depends_is_a_problem(self):
        page = self.scan("# Page\n\n:::{depends} Widget::size\n## Inside\n\nText.\n:::\n")
        self.assertEqual([line for line, _message in page.problems], [4])

    def test_depends_without_target_is_a_problem(self):
        page = self.scan("# Page\n\n:::{depends}\nText.\n:::\n")
        self.assertIn("names no target", page.problems[0][1])

    def test_literalinclude_without_markers_is_a_problem(self):
        page = self.scan(
            "# Page\n\n```{literalinclude} ../../src/demo/widget.cpp\n:lines: 1-3\n```\n"
        )
        self.assertEqual(page.uses, [])
        self.assertIn("marker region", page.problems[0][1])

    def test_split_title(self):
        self.assertEqual(split_title("Widget::size"), (None, "Widget::size"))
        self.assertEqual(split_title("the size <Widget::size>"), ("the size", "Widget::size"))
        self.assertEqual(split_title("std::vector<int>"), (None, "std::vector<int>"))
