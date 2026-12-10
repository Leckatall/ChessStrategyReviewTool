"""Sphinx extension: the {cref} role, the {depends} and {test-index} directives, and the
reference check.

On every build it builds the symbol index beside the output folder, then checks every page's
references after reading (env-check-consistency, which runs on incremental builds too, so a code
change that breaks a reference on an unchanged page is still reported). Each problem is a Sphinx
warning, so `docs` and `docs_build` (-W) fail on it while the preview still builds. Expired stamps
are not checked here: that is docs_refs, so a page can wait for review without breaking the build.

{test-index} renders every test suite from the symbol index's XML (test_index.py). It returns
section nodes, which MyST places under the page's own heading and Sphinx lists in the page's
table of contents, and gives each suite and support entry a label for {ref}.
"""

import re
import xml.etree.ElementTree as ET
from pathlib import Path

from docutils import nodes
from sphinx.util import logging
from sphinx.util.docutils import SphinxDirective

from .check import Resolver, resolve_problems
from .index import IndexBuildError, build_index
from .pages import scan_page, split_title
from .test_index import LAYERS, build_test_index

_REPO_ROOT = Path(__file__).resolve().parents[3]
_logger = logging.getLogger(__name__)


def cref_role(name, rawtext, text, lineno, inliner, options=None, content=()):
    """Renders a reference: its title as plain text, or else its target as inline code."""
    title, target = split_title(text)
    if title:
        return [nodes.inline(rawtext, title)], []
    return [nodes.literal(rawtext, target)], []


class DependsDirective(SphinxDirective):
    """Tags the Markdown in its body as relying on its targets; renders only the body.

    With no body it tags its section (see docs/conventions/documentation/code-references.md) and renders
    nothing. The targets are read by the check, not here.
    """

    has_content = True
    optional_arguments = 1
    final_argument_whitespace = True

    def run(self):
        if not self.content:
            return []
        container = nodes.container()
        self.state.nested_parse(self.content, self.content_offset, container)
        return list(container.children)


def test_index_label(name):
    """The {ref} label of a suite or support entry: `TestBoard` → `test-index-testboard`."""
    return "test-index-" + re.sub(r"[^a-z0-9]+", "-", name.lower()).strip("-")


def _runs(paragraph):
    """Docutils nodes for one paragraph of `(kind, text)` runs."""
    node = nodes.paragraph()
    for kind, text in paragraph:
        if kind == "code":
            node += nodes.literal(text, text)
        elif kind == "strong":
            node += nodes.strong(text, text)
        else:
            node += nodes.Text(text)
    return node


def _description(description):
    return [_runs(paragraph) for paragraph in description]


def _literal_cell(text):
    return [nodes.paragraph("", "", nodes.literal(text, text))]


def _table(headers, rows):
    """A two-column table: a name column, then a description column."""
    table = nodes.table(classes=["test-index"])
    group = nodes.tgroup(cols=len(headers))
    table += group
    for width in (35, 65):
        group += nodes.colspec(colwidth=width)
    head_row = nodes.row()
    for header in headers:
        head_row += nodes.entry("", nodes.paragraph(text=header))
    group += nodes.thead("", head_row)
    body = nodes.tbody()
    for cells in rows:
        row = nodes.row()
        for cell in cells:
            entry = nodes.entry()
            entry.extend(cell)
            row += entry
        body += row
    group += body
    return table


def _member_table(headers, rows):
    return _table(headers, [(_literal_cell(row.signature), _description(row.description))
                            for row in rows])


class TestIndexDirective(SphinxDirective):
    """Renders every Qt Test suite in tests/ and the support code they share.

    Takes no arguments: the suites come from the symbol index's XML and tests/CMakeLists.txt, so a
    new test appears without a page edit. Each problem test_index.py finds is a warning located at
    the test source, so `docs` fails on a missing doc comment or an unregistered test.
    """

    has_content = False

    def run(self):
        xml_dir = getattr(self.env.app, "code_refs_xml_dir", None)
        if xml_dir is None:
            return self._unavailable("the symbol index wasn't built")
        try:
            test_index = build_test_index(xml_dir, _REPO_ROOT)
        except (OSError, ET.ParseError) as error:
            return self._unavailable(f"the symbol index can't be read: {error}")

        for path in test_index.files:
            self.env.note_dependency(str(_REPO_ROOT / path))
        for problem in test_index.problems:
            _logger.warning(problem.message, location=f"{problem.file}:{problem.line}",
                            type="code-refs", subtype="test-index")

        self._support_titles = {entry.header: entry.title for entry in test_index.support}
        sections = []
        for layer, heading in LAYERS:
            suites = test_index.suites_in(layer)
            if not suites:
                continue
            section = self._section(heading, f"test-index-layer-{layer}")
            section.extend(self._suite(suite) for suite in suites)
            sections.append(section)
        if test_index.support:
            section = self._section("Test support", "test-index-support")
            section += nodes.paragraph(
                "", "Code in ", nodes.literal("tests/support/", "tests/support/"),
                nodes.Text(" shared by several suites."))
            section.extend(self._support(entry) for entry in test_index.support)
            sections.append(section)
        self._resolve_links(sections)
        return sections

    def _unavailable(self, reason):
        _logger.warning(f"The test index has no content: {reason}", location=self.get_location(),
                        type="code-refs", subtype="test-index")
        return [nodes.paragraph(text=f"The test index needs Doxygen on PATH: {reason}.")]

    def _section(self, title, label):
        section = nodes.section()
        section["names"].append(label)
        section += nodes.title(title, title)
        self.state.document.note_explicit_target(section, section)
        return section

    def _link(self, name):
        """A link to a suite's or support entry's section, filled in by _resolve_links."""
        reference = nodes.reference("", "", nodes.literal(name, name), internal=True)
        reference["test_index_target"] = test_index_label(name)
        return reference

    def _resolve_links(self, sections):
        ids = {}
        for section in sections:
            for node in section.findall(nodes.section):
                for name in node["names"]:
                    ids[name] = node["ids"][0]
        for section in sections:
            for reference in section.findall(nodes.reference):
                target = reference.attributes.pop("test_index_target", None)
                if target is not None:
                    reference["refid"] = ids[target]

    def _facts(self, *facts):
        """One paragraph of `**label:** value` pairs separated by ` · `."""
        paragraph = nodes.paragraph()
        for index, (label, values) in enumerate(facts):
            if index:
                paragraph += nodes.Text(" · ")
            paragraph += nodes.strong(f"{label}:", f"{label}:")
            paragraph += nodes.Text(" ")
            for value_index, value in enumerate(values):
                if value_index:
                    paragraph += nodes.Text(", ")
                paragraph += value
        return paragraph

    def _suite(self, suite):
        name = suite.short_name
        section = self._section(name, test_index_label(name))
        section.extend(_description(suite.description))
        facts = [("Source", [nodes.literal(suite.file, suite.file)])]
        if suite.ctest:
            facts.append(("ctest", [nodes.literal(suite.ctest, suite.ctest)]))
        if suite.uses:
            facts.append(("Uses", [self._link(self._support_titles[header])
                                   if header in self._support_titles
                                   else nodes.literal(header, header)
                                   for header in suite.uses]))
        section += self._facts(*facts)
        section += _table(("Test case", "What it checks"),
                          [(_literal_cell(row.name), _description(row.description))
                           for row in suite.cases])
        if suite.setup:
            section += nodes.rubric("Setup", "Setup")
            section += _member_table(("Hook or field", "Description"), suite.setup)
        if suite.helpers:
            section += nodes.rubric("Helpers", "Helpers")
            section += _member_table(("Helper", "Description"), suite.helpers)
        return section

    def _support(self, entry):
        section = self._section(entry.title, test_index_label(entry.title))
        section.extend(_description(entry.description))
        facts = [("Source", [nodes.literal(entry.header, entry.header)])]
        if entry.used_by:
            facts.append(("Used by", [self._link(name) for name in entry.used_by]))
        section += self._facts(*facts)
        if entry.members:
            section += _member_table(("Member", "Description"), entry.members)
        return section


def build_symbol_index(app, config):
    """Builds the index beside the output folder; a failure is a warning, never an exception."""
    outdir = Path(app.outdir)
    index_dir = outdir.parent / f"{outdir.name}-refs-index"
    try:
        app.code_refs_index = build_index(_REPO_ROOT, index_dir)
        app.code_refs_xml_dir = index_dir / "xml"
    except (IndexBuildError, OSError) as error:
        app.code_refs_index = None
        app.code_refs_xml_dir = None
        _logger.warning(str(error), type="code-refs", subtype="index")


def check_references(app, env):
    """Reports every page's unresolved references, bare inline code and unused stamps."""
    resolver = Resolver(_REPO_ROOT, getattr(app, "code_refs_index", None))
    for docname in sorted(env.found_docs):
        page = scan_page(env.doc2path(docname), _REPO_ROOT)
        for problem in resolve_problems(page, resolver):
            _logger.warning(problem.message, location=(docname, problem.line),
                            type="code-refs", subtype="reference")


def setup(app):
    app.add_role("cref", cref_role)
    app.add_directive("depends", DependsDirective)
    app.add_directive("test-index", TestIndexDirective)
    app.connect("config-inited", build_symbol_index)
    app.connect("env-check-consistency", check_references)
    return {"parallel_read_safe": True, "parallel_write_safe": True}
