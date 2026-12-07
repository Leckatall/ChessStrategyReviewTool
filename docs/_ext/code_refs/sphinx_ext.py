"""Sphinx extension: the {cref} role, the {depends} directive and the reference check.

On every build it builds the symbol index beside the output folder, then checks every page's
references after reading (env-check-consistency, which runs on incremental builds too, so a code
change that breaks a reference on an unchanged page is still reported). Each problem is a Sphinx
warning, so `docs` and `docs_build` (-W) fail on it while the preview still builds. Expired stamps
are not checked here: that is docs_refs, so a page can wait for review without breaking the build.
"""

from pathlib import Path

from docutils import nodes
from sphinx.util import logging
from sphinx.util.docutils import SphinxDirective

from .check import Resolver, resolve_problems
from .index import IndexBuildError, build_index
from .pages import scan_page, split_title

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

    With no body it tags its section (see docs/conventions/code-references.md) and renders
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


def build_symbol_index(app, config):
    """Builds the index beside the output folder; a failure is a warning, never an exception."""
    outdir = Path(app.outdir)
    index_dir = outdir.parent / f"{outdir.name}-refs-index"
    try:
        app.code_refs_index = build_index(_REPO_ROOT, index_dir)
    except (IndexBuildError, OSError) as error:
        app.code_refs_index = None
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
    app.connect("config-inited", build_symbol_index)
    app.connect("env-check-consistency", check_references)
    return {"parallel_read_safe": True, "parallel_write_safe": True}
