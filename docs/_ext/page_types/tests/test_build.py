"""Builds small Sphinx projects with MyST and the extension, and checks the warnings and HTML."""

import io
import re
import tempfile
import textwrap
import unittest
from pathlib import Path

from sphinx.application import Sphinx
from sphinx.util.docutils import docutils_namespace, patch_docutils

from page_types.types import TYPES

_EXT_DIR = Path(__file__).resolve().parents[2]

CONF = f"""\
import sys
sys.path.insert(0, {str(_EXT_DIR)!r})
extensions = ["myst_parser", "page_types.sphinx_ext"]
myst_enable_extensions = ["colon_fence"]
myst_heading_anchors = 3
suppress_warnings = ["toc.not_included"]
"""


def page(front_matter, title, body="Body text."):
    """A page's Markdown: its front matter (a YAML string, or None), title and body."""
    head = f"---\n{textwrap.dedent(front_matter).strip()}\n---\n" if front_matter else ""
    return f"{head}# {title}\n\n{textwrap.dedent(body).strip()}\n"


def design(status, title, body="Body text.", extra=""):
    """A feature design page with this status."""
    return page(f"type: feature-design\nstatus: {status}\n{extra}", title, body)


def requirements(status, title, extra=""):
    """A requirements page with this status."""
    return page(f"type: requirements\nstatus: {status}\n{extra}", title)


class Project:
    """A temporary Sphinx project built once to HTML; keeps its warnings and environment."""

    def __init__(self, pages):
        self._temp = tempfile.TemporaryDirectory(prefix="page-types-test-")
        root = Path(self._temp.name)
        self.src = root / "src"
        self.out = root / "out"
        pages = {"index.md": page("type: product-overview", "Home"), **pages}
        for rel, text in pages.items():
            path = self.src / rel
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(text, encoding="utf-8", newline="\n")
        (self.src / "conf.py").write_text(CONF, encoding="utf-8")
        warnings = io.StringIO()
        with patch_docutils(self.src), docutils_namespace():
            app = Sphinx(self.src, self.src, self.out, root / "doctrees", "html",
                         status=None, warning=warnings, freshenv=True)
            app.build()
        self.env = app.env
        self.warnings = warnings.getvalue()

    def cleanup(self):
        self._temp.cleanup()

    def warnings_for(self, rel):
        """The warning lines located in the page `rel` (a path under the source folder)."""
        name = rel.replace("/", "\\") if "\\" in self.warnings else rel
        return [line for line in self.warnings.splitlines() if name in line]

    def html(self, docname):
        return (self.out / f"{docname}.html").read_text(encoding="utf-8")

    def body(self, docname):
        """The HTML from the page's title to the end of its body, tags and all."""
        html = self.html(docname)
        start = html.index("<h1")
        return html[start:html.index("Body text.", start)]

    def text_after_title(self, docname):
        """The text between the page's title and its body, with the tags removed."""
        body = self.body(docname)
        return _text(body[body.index("</h1>"):])


def _text(html):
    """The text of some HTML: heading links and tags removed, whitespace collapsed, curly
    apostrophes made straight."""
    html = re.sub(r'<a class="headerlink".*?</a>', "", html)
    return " ".join(re.sub(r"<[^>]+>", " ", html).split()).replace("’", "'")


class ValidPagesTest(unittest.TestCase):
    """One project of valid pages: each builds without a warning and shows the right note."""

    @classmethod
    def setUpClass(cls):
        cls.project = Project({
            "design/features/proposed.md": design("proposed", "Proposed design"),
            "design/features/partly.md": design("partly built", "Partly built design", """\
                ## Later section

                :::{planned} Stage 3
                :::

                Body text.
                """),
            "design/features/built.md": design("built", "Built design"),
            "design/features/new.md": design("built", "New design"),
            "design/features/superseded.md": design(
                "superseded", "Superseded design", extra="superseded-by: new.md"),
            "design/features/withdrawn.md": design("withdrawn", "Withdrawn design"),
            "design/specifications/stamped.md": page("""\
                type: specification
                status: built
                code-refs:
                  demo::Widget::size: 0123456789ab
                  src/demo/widget.cpp#clamp: ba9876543210
                """, "Stamped specification"),
            "requirements/proposed.md": requirements("proposed", "Proposed requirements"),
            "requirements/accepted.md": requirements("accepted", "Accepted requirements"),
            "requirements/implemented.md": requirements("implemented", "Implemented requirements"),
            "requirements/v2.md": requirements("implemented", "Requirements v2"),
            "requirements/superseded.md": requirements(
                "superseded", "Superseded requirements", extra="superseded-by: v2.md"),
            "requirements/withdrawn.md": requirements("withdrawn", "Withdrawn requirements"),
            "architecture/overview.md": page("type: architecture", "Architecture"),
        })

    @classmethod
    def tearDownClass(cls):
        cls.project.cleanup()

    def test_valid_pages_build_without_a_warning(self):
        self.assertEqual(self.project.warnings, "")

    def assertNoteAfterTitle(self, docname, note):
        self.assertTrue(self.project.text_after_title(docname).startswith(f"Note {note}"),
                        self.project.text_after_title(docname))

    def test_design_notes(self):
        self.assertNoteAfterTitle("design/features/proposed",
                                  "Status: proposed. This design isn't built yet.")
        self.assertNoteAfterTitle(
            "design/features/partly",
            "Status: partly built. Sections marked as planned describe code that isn't written"
            " yet.")
        self.assertNoteAfterTitle(
            "design/features/withdrawn",
            "Status: withdrawn. This design won't be built. The page is kept as a record.")

    def test_requirements_notes(self):
        self.assertNoteAfterTitle(
            "requirements/proposed",
            "Status: proposed. These requirements are put forward for review and aren't agreed"
            " yet.")
        self.assertNoteAfterTitle(
            "requirements/accepted",
            "Status: accepted. These requirements are agreed and steer the work, but aren't all"
            " built yet.")
        self.assertNoteAfterTitle(
            "requirements/withdrawn",
            "Status: withdrawn. These requirements were dropped. The page is kept as a record.")

    def test_built_and_implemented_pages_have_no_note(self):
        for docname in ("design/features/built", "requirements/implemented",
                        "architecture/overview", "index"):
            self.assertNotIn("admonition", self.project.body(docname), docname)

    def test_superseded_note_links_to_the_replacement_by_its_title(self):
        self.assertNoteAfterTitle(
            "design/features/superseded",
            "Status: superseded by New design . This page is kept as a record.")
        self.assertRegex(self.project.body("design/features/superseded"),
                         r'<em><a class="reference internal" href="new.html">'
                         r'<span[^>]*>New design</span></a></em>')
        self.assertNoteAfterTitle(
            "requirements/superseded",
            "Status: superseded by Requirements v2 . This page is kept as a record.")

    def test_planned_renders_its_text_as_a_note(self):
        html = self.project.html("design/features/partly")
        self.assertRegex(html, r'<div class="planned admonition note">')
        self.assertIn("Later section Note Planned: Stage 3. This section describes code that isn't"
                      " written yet.", _text(html))

    def test_notes_are_typeset_like_the_page(self):
        self.assertIn("isn’t built yet", self.project.body("design/features/proposed"))
        self.assertIn("isn’t written yet", self.project.html("design/features/partly"))

    def test_front_matter_arrives_as_strings_beside_code_refs(self):
        metadata = self.project.env.metadata["design/specifications/stamped"]
        self.assertEqual(metadata["type"], "specification")
        self.assertEqual(metadata["status"], "built")
        superseded = self.project.env.metadata["design/features/superseded"]
        self.assertEqual(superseded["superseded-by"], "new.md")
        self.assertEqual(superseded["status"], "superseded")
        for value in (*metadata.values(), superseded["superseded-by"]):
            if not isinstance(value, dict):
                self.assertIsInstance(value, (str, int))

    def test_front_matter_renders_nothing(self):
        body = self.project.body("design/specifications/stamped")
        self.assertNotIn("code-refs", body)
        self.assertNotIn("specification</", body.split("</h1>", 1)[1])


class InvalidPagesTest(unittest.TestCase):
    """One project of broken pages: each warns, located at its page."""

    @classmethod
    def setUpClass(cls):
        cls.project = Project({
            "notype.md": page(None, "No type"),
            "design/features/built.md": design("built", "Built design", """\
                ## Section

                :::{planned} Stage 2
                :::
                """),
            "design/features/body.md": design("partly built", "Planned with a body", """\
                ## Section

                :::{planned} Stage 2
                A body.
                :::
                """),
            "design/features/gone.md": design(
                "superseded", "Gone", extra="superseded-by: missing.md"),
            "design/wrong-home.md": design("built", "Wrong home"),
        })

    @classmethod
    def tearDownClass(cls):
        cls.project.cleanup()

    def test_page_without_type_warns(self):
        warnings = self.project.warnings_for("notype.md")
        self.assertEqual(len(warnings), 1, self.project.warnings)
        self.assertIn("no 'type'", warnings[0])

    def test_planned_on_a_built_page_warns(self):
        warnings = self.project.warnings_for("design/features/built.md")
        self.assertEqual(len(warnings), 1, self.project.warnings)
        self.assertIn("{planned} marks a section", warnings[0])
        self.assertIn("'status: built'", warnings[0])

    def test_planned_with_a_body_is_an_error(self):
        warnings = self.project.warnings_for("design/features/body.md")
        self.assertEqual(len(warnings), 1, self.project.warnings)
        self.assertIn("planned", warnings[0])
        self.assertIn("content", warnings[0].lower())

    def test_dangling_superseded_by_warns_and_renders_no_note(self):
        warnings = self.project.warnings_for("design/features/gone.md")
        self.assertEqual(len(warnings), 1, self.project.warnings)
        self.assertIn("names no page", warnings[0])
        self.assertNotIn("admonition", self.project.body("design/features/gone"))

    def test_page_outside_its_home_warns(self):
        warnings = self.project.warnings_for("design/wrong-home.md")
        self.assertEqual(len(warnings), 1, self.project.warnings)
        self.assertIn("lives in design/features/", warnings[0])


def _governing_pages():
    """Every page the type list links to, with the headings its anchors name."""
    headings = {}
    for page_type in TYPES:
        sections = headings.setdefault(page_type.governing, [])
        if page_type.anchor:
            sections.append(page_type.anchor.replace("-", " ").capitalize())
    return {f"{docname}.md": page("type: convention", docname.rsplit("/", 1)[1],
                                  "".join(f"## {heading}\n\nText.\n\n" for heading in sections)
                                  + "Body text.")
            for docname, sections in headings.items()}


class PageTypeTableTest(unittest.TestCase):
    """The table lists every type, in order, and links each to its governing page or section."""

    @classmethod
    def setUpClass(cls):
        cls.project = Project({
            **_governing_pages(),
            "conventions/table.md": page("type: convention", "Table", """\
                :::{page-type-table}
                :::

                Body text.
                """),
        })
        html = cls.project.html("conventions/table")
        cls.rows = re.findall(r"<tr[^>]*>(.*?)</tr>", html, re.DOTALL)

    @classmethod
    def tearDownClass(cls):
        cls.project.cleanup()

    def test_table_builds_without_a_warning(self):
        self.assertEqual(self.project.warnings, "")

    def test_one_row_per_type_in_order(self):
        self.assertEqual(len(self.rows), len(TYPES) + 1)
        self.assertIn("<code", self.rows[0])
        for row, page_type in zip(self.rows[1:], TYPES):
            self.assertIn(f"{page_type.name}</span></a>", row)
            self.assertIn(f"<span class=\"pre\">{page_type.key}</span>", row)

    def test_links_reach_the_governing_page_and_section(self):
        for row, page_type in zip(self.rows[1:], TYPES):
            href = f"documentation/{page_type.governing.rsplit('/', 1)[1]}.html"
            if page_type.anchor:
                href += f"#{page_type.anchor}"
            self.assertIn(f'href="{href}"', row)

    def test_homes_and_statuses(self):
        rows = dict(zip((page_type.key for page_type in TYPES), self.rows[1:]))
        self.assertIn("any folder", rows["group"])
        self.assertIn("index.md", rows["product-overview"])
        self.assertIn("design/features/", rows["feature-design"])
        self.assertIn("none", rows["architecture"])
        self.assertNotIn("none", rows["specification"])
        for status in ("proposed", "partly", "built", "superseded", "withdrawn"):
            self.assertIn(f">{status}<", rows["component-design"])


if __name__ == "__main__":
    unittest.main()
