"""The {adr-table} directive: a table of every ADR in docs/adr/, built from the ADR files.

The ADR files are the decision log (docs/conventions/documentation/architecture-decision-records.md), so the
table is generated rather than written by hand: a new or retitled ADR shows up without a page edit.
Each row holds the ADR's identifier, linked to the ADR, and the decision title from its heading.
"""

import re
from pathlib import Path

from docutils import nodes
from sphinx import addnodes
from sphinx.util import logging
from sphinx.util.docutils import SphinxDirective

_ADR_FILE = re.compile(r"^\d{4}-.+\.md$")
_ADR_HEADING = re.compile(r"^# (?P<id>ADR-\d{4}): (?P<title>.+?)\s*$")
_logger = logging.getLogger(__name__)


def _adrs(adr_dir):
    """Returns (file, identifier, title) for each ADR file in adr_dir, in identifier order.

    The identifier and title come from the file's first line, `# ADR-NNNN: Title`. A file whose
    first line doesn't match is returned with identifier and title None.
    """
    adrs = []
    for path in sorted(adr_dir.iterdir()):
        if not path.is_file() or not _ADR_FILE.match(path.name):
            continue
        with path.open(encoding="utf-8") as file:
            first_line = file.readline()
        match = _ADR_HEADING.match(first_line)
        adrs.append((path, match["id"], match["title"]) if match else (path, None, None))
    return adrs


def _row(*cells):
    """Returns a table row with one entry per cell, each cell a list of inline nodes."""
    row = nodes.row()
    for cell in cells:
        row += nodes.entry("", nodes.paragraph("", "", *cell))
    return row


class AdrTableDirective(SphinxDirective):
    """Renders a table of every ADR in docs/adr/ with columns Id and Decision.

    Takes no arguments. An ADR file whose first line is not `# ADR-NNNN: Title` is a warning at
    that file, so `docs` fails on it.
    """

    has_content = False

    def run(self):
        adr_dir = Path(self.env.srcdir) / "adr"
        _table_docs(self.env).add(self.env.docname)

        table = nodes.table(classes=["adr-table"])
        group = nodes.tgroup(cols=2)
        table += group
        group += nodes.colspec(colwidth=1)
        group += nodes.colspec(colwidth=6)
        head = nodes.thead()
        head += _row([nodes.Text("Id")], [nodes.Text("Decision")])
        group += head
        body = nodes.tbody()
        group += body

        for path, identifier, title in _adrs(adr_dir):
            self.env.note_dependency(str(path))
            if identifier is None:
                _logger.warning("ADR heading is not '# ADR-NNNN: Title'", location=f"{path}:1",
                                type="adr-table")
                continue
            link = addnodes.pending_xref(
                "", nodes.inline(text=identifier), refdomain="std", reftype="doc",
                reftarget=f"/adr/{path.stem}", refexplicit=True, refwarn=True,
                refdoc=self.env.docname,
            )
            body += _row([link], [nodes.Text(title)])
        return [table]


def _table_docs(env):
    """Returns the pages that use the directive, a set kept in the environment between builds."""
    if not hasattr(env, "adr_table_docs"):
        env.adr_table_docs = set()
    return env.adr_table_docs


def _purge_doc(app, env, docname):
    """Forgets a page that is about to be reread or was removed; reading it records it again."""
    _table_docs(env).discard(docname)


def _merge_info(app, env, docnames, other):
    """Takes the pages a parallel reader recorded into the main environment."""
    _table_docs(env).update(_table_docs(other) & set(docnames))


def _outdated(app, env, added, changed, removed):
    """Rereads the pages with a table when an ADR is added or removed.

    A changed ADR needs no handling here: the directive notes each ADR file as a dependency.
    """
    if any(docname.startswith("adr/") for docname in added | removed):
        return sorted(_table_docs(env))
    return []


def setup(app):
    """Registers the {adr-table} directive and the hooks that keep its pages up to date."""
    app.add_directive("adr-table", AdrTableDirective)
    app.connect("env-purge-doc", _purge_doc)
    app.connect("env-merge-info", _merge_info)
    app.connect("env-get-outdated", _outdated)
    return {"parallel_read_safe": True, "parallel_write_safe": True}
