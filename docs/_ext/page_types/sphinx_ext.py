"""Sphinx extension: the page-type checks, the status note, and the {planned} and
{page-type-table} directives.

Each page's front matter reaches the extension through `env.metadata[docname]`, where MyST puts
every top-level key as a string. After reading, every page is checked (env-check-consistency,
which runs on incremental builds too, so a page whose replacement was removed is still reported).
Each problem is a Sphinx warning, so `docs` and `docs_build` (-W) fail on it.

As each page is read, a transform puts its status note directly after its title, and each
{planned} note is checked against the page's status. Links to other pages are MyST's own cross-references, so
they resolve to the page's title, or to a section by its heading anchor, as a Markdown link does.
The extension keeps no state of its own, so pages can be read in parallel.
"""

from docutils import nodes
from sphinx import addnodes
from sphinx.util import logging
from sphinx.transforms import SphinxTransform
from sphinx.util.docutils import SphinxDirective

from .check import planned_problem, problems, superseded_docname
from .types import BY_KEY, PLANNED_TEXT, SUPERSEDED, TYPES

_logger = logging.getLogger(__name__)
_PLANNED_CLASS = "planned"


def _page_link(refdoc, docname, anchor=None, text=None):
    """A link to page `docname` (or its section `anchor`), resolved by MyST.

    Shows `text`, or else the page's title.
    """
    return addnodes.pending_xref(
        "", nodes.inline(text or "", text or ""), refdomain="doc", reftype="myst",
        reftarget=docname, reftargetid=anchor, refdoc=refdoc, refexplicit=text is not None,
    )


def _status_note(docname, metadata, all_docnames):
    """The note a page's status renders, or None for a silent or invalid status."""
    page_type = BY_KEY.get(metadata.get("type"))
    status = metadata.get("status")
    if page_type is None or page_type.statuses is None:
        return None
    text = page_type.statuses.notes.get(status)
    if text is None:
        return None
    paragraph = nodes.paragraph()
    if status == SUPERSEDED:
        replacement = superseded_docname(docname, metadata.get("superseded-by", ""))
        if replacement not in all_docnames:
            return None
        paragraph += nodes.strong(text=f"Status: {status}")
        paragraph += nodes.Text(" by ")
        paragraph += nodes.emphasis("", "", _page_link(docname, replacement))
        paragraph += nodes.Text(f". {text}")
    else:
        paragraph += nodes.strong(text=f"Status: {status}.")
        paragraph += nodes.Text(f" {text}")
    return nodes.note("", paragraph, classes=["page-status"])


def _insert_after_title(doctree, node):
    """Puts `node` directly after the page's title, or first if the page has none."""
    section = next(iter(doctree.findall(nodes.section)), None)
    if section is not None and section.children and isinstance(section[0], nodes.title):
        section.insert(1, node)
    else:
        doctree.insert(0, node)


class StatusNoteTransform(SphinxTransform):
    """Puts the page's status note directly after its title.

    Runs before smart quotes (priority 750), so the note's apostrophes are typeset like the rest
    of the page. MyST has already put the page's front matter in `env.metadata` while parsing it.
    """

    default_priority = 700

    def apply(self, **kwargs):
        note = _status_note(self.env.docname, self.env.metadata.get(self.env.docname, {}),
                            self.env.found_docs)
        if note is not None:
            _insert_after_title(self.document, note)


def check_planned(app, doctree):
    """Warns at each {planned} note on a page whose status doesn't allow one.

    Runs on doctree-read after Sphinx's own metadata collector, so the page's front matter is in
    `env.metadata`.
    """
    problem = planned_problem(app.env.metadata.get(app.env.docname, {}))
    if problem is None:
        return
    for planned in doctree.findall(nodes.note):
        if _PLANNED_CLASS in planned["classes"]:
            _logger.warning(problem, location=planned, type="page-types", subtype="planned")


def check_pages(app, env):
    """Reports every page whose type, status, `superseded-by` or place breaks the rules."""
    for docname in sorted(env.found_docs):
        for message in problems(docname, env.metadata.get(docname, {}), env.found_docs):
            _logger.warning(message, location=docname, type="page-types", subtype="front-matter")


class PlannedDirective(SphinxDirective):
    """Marks a section as describing code that isn't written yet.

    Empty, directly under the section's heading, with the stage that will build the section as its
    argument (free text). Renders a note; a body is an error. Allowed only on a page whose status
    is proposed or partly built, which check_planned checks.
    """

    required_arguments = 1
    final_argument_whitespace = True
    has_content = False
    option_spec = {}

    def run(self):
        paragraph = nodes.paragraph()
        paragraph += nodes.strong(text=f"Planned: {self.arguments[0]}.")
        paragraph += nodes.Text(f" {PLANNED_TEXT}")
        note = nodes.note("", paragraph, classes=[_PLANNED_CLASS])
        self.set_source_info(note)
        return [note]


def _row(cells):
    """A table row with one entry per cell, each cell a list of inline nodes."""
    row = nodes.row()
    for cell in cells:
        row += nodes.entry("", nodes.paragraph("", "", *cell))
    return row


def _literals(values):
    """Inline nodes for values shown as literals, separated by commas."""
    shown = []
    for index, value in enumerate(values):
        if index:
            shown.append(nodes.Text(", "))
        shown.append(nodes.literal(value, value))
    return shown


class PageTypeTableDirective(SphinxDirective):
    """Renders the page-types table from the type list, one row per type in its order.

    Takes no argument or body. Columns: Type (linked to the page or section that governs it),
    `type` value, Home and Statuses.
    """

    has_content = False

    def run(self):
        table = nodes.table(classes=["page-type-table"])
        group = nodes.tgroup(cols=4)
        table += group
        for width in (3, 3, 3, 6):
            group += nodes.colspec(colwidth=width)
        group += nodes.thead("", _row([
            [nodes.Text("Type")],
            [nodes.literal("type", "type"), nodes.Text(" value")],
            [nodes.Text("Home")],
            [nodes.Text("Statuses")],
        ]))
        body = nodes.tbody()
        group += body
        for page_type in TYPES:
            home = page_type.home
            body += _row([
                [_page_link(self.env.docname, page_type.governing, page_type.anchor,
                            page_type.name)],
                _literals([page_type.key]),
                [nodes.Text(home.describe())] if home.kind == "anywhere"
                else _literals([home.describe()]),
                _literals(page_type.statuses.values) if page_type.statuses
                else [nodes.Text("none")],
            ])
        self.set_source_info(table)
        return [table]


def setup(app):
    """Registers the directives and the hooks that add status notes and check every page."""
    app.setup_extension("myst_parser")
    app.add_directive("planned", PlannedDirective)
    app.add_directive("page-type-table", PageTypeTableDirective)
    app.add_transform(StatusNoteTransform)
    # After Sphinx's metadata collector (priority 500), which fills env.metadata on doctree-read.
    app.connect("doctree-read", check_planned, priority=600)
    app.connect("env-check-consistency", check_pages)
    return {"parallel_read_safe": True, "parallel_write_safe": True}
