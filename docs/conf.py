"""Sphinx configuration for the CSRT documentation site. Build it with the docs CMake target."""

import re
import shutil
import subprocess
import sys
from pathlib import Path

from sphinx.util import logging

# Local extensions live in docs/_ext. code_refs gives pages the {cref} role and {depends}
# directive and checks their references to code: docs/conventions/documentation/code-references.md.
# adr_table gives the {adr-table} directive, the table of ADRs on
# architecture/architecture-decisions.md. page_types checks each page's front-matter type and
# status, renders the status note and gives the {planned} and {page-type-table} directives:
# docs/conventions/documentation/documentation-conventions.md.
sys.path.insert(0, str(Path(__file__).resolve().parent / "_ext"))

project = "ChessStrategyReviewTool"

extensions = [
    "myst_parser",
    "sphinxcontrib.mermaid",
    "breathe",
    "api_reference",
    "code_refs.sphinx_ext",
    "adr_table",
    "page_types.sphinx_ext",
    "dsl_diagram.sphinx",
]

# MyST: :::{note} admonitions, "Term / : definition" lists, GitHub-style anchors for headings
# down to ###, and plain ```mermaid fences rendered as diagrams, so pages read the same on GitHub.
myst_enable_extensions = ["colon_fence", "deflist"]
myst_heading_anchors = 3
myst_fence_as_directive = ["mermaid"]

# dsl_diagram (the dsl-diagram package) gives the {diagram} directive, which draws a diagram
# written in the page as an inline SVG. diagram.toml holds the site theme and names the Lato faces
# in fonts/, which the build copies into _static. The elbow provider draws ports as elbow transits.
# The figures follow Breeze's data-theme attribute when the reader switches between light and dark.
diagram_config = "diagram.toml"
diagram_providers = ["elbow"]
diagram_scheme_attribute = "data-theme"

exclude_patterns = ["_build"]

html_theme = "breeze"
html_title = "CSRT"
html_static_path = ["_static"]

# Breeze: header tabs off, so the sidebar shows the whole table of contents instead of each page
# becoming a tab. A group is a root page whose own toctree nests the group's pages under it; a
# group without a root page yet is a caption on its toctree in index.md. The secondary sidebar
# drops the GitHub stars badge, which calls the GitHub API from the reader's browser.
html_theme_options = {
    "header_tabs": False,
    "external_links": ["https://github.com/Leckatall/ChessStrategyReviewTool"],
    "sidebar_secondary": ["sidebar-toc.html", "edit-this-page.html"],
}

# Read by Breeze's "Edit this page" link.
html_context = {
    "github_user": "Leckatall",
    "github_repo": "ChessStrategyReviewTool",
    "github_version": "main",
    "doc_path": "docs",
}

# Breeze loads sphinxext.opengraph itself. Its share-preview images are off: the site isn't published.
ogp_social_cards = {"enable": False}

# Breathe: the API reference pages in api/ render the Doxygen XML that run_doxygen() writes.
# breathe_projects is filled in by run_doxygen(), because the XML goes beside the Sphinx output
# folder, which is only known once Sphinx starts. "undoc-members" keeps a member whose doc comment
# is missing visible in the preview; the docs build fails on it anyway (see run_doxygen()).
# "On this page" lists a page's sections only, not every C++ object on it.
toc_object_entries = False

breathe_default_project = "csrt"
breathe_default_members = ("members", "undoc-members")

_DOCS_DIR = Path(__file__).resolve().parent
_REPO_ROOT = _DOCS_DIR.parent
_DOXYGEN_WARNING = re.compile(r"^(?P<path>.+?):(?P<line>\d+): (?:warning|error): (?P<text>.*)$")
_logger = logging.getLogger(__name__)


def _source_location(path, line):
    """Returns path:line relative to the repo root where possible, as Sphinx prints locations."""
    try:
        path = Path(path).resolve().relative_to(_REPO_ROOT).as_posix()
    except ValueError:
        pass
    return f"{path}:{line}"


def _report_doxygen_warnings(stderr):
    """Passes each Doxygen warning on as a Sphinx warning, so `-W` fails the docs build on it.

    Doxygen wraps some warnings (parameter lists, for one) over several lines; a line that
    doesn't start with path:line: continues the warning before it.
    """
    warnings = []
    for line in stderr.splitlines():
        if not line.strip():
            continue
        match = _DOXYGEN_WARNING.match(line)
        if match:
            location = _source_location(match["path"], match["line"])
            warnings.append([location, match["text"]])
        elif warnings:
            warnings[-1][1] += "\n" + line
        else:
            warnings.append([None, line])
    for location, text in warnings:
        _logger.warning(text, location=location, type="doxygen", subtype="warning")


def run_doxygen(app, config):
    """Runs Doxygen with docs/Doxyfile and points Breathe at its XML.

    Runs on config-inited, so it happens on every build, preview included, before any page reads
    the XML. A problem here is only ever a Sphinx warning, never an exception: `docs` and
    `docs_build` fail on warnings (`-W`), while the preview, which has no `-W`, still builds.
    """
    outdir = Path(app.outdir)
    doxygen_dir = outdir.parent / f"{outdir.name}-doxygen"
    config.breathe_projects = {"csrt": str(doxygen_dir / "xml")}

    doxygen = shutil.which("doxygen")
    if doxygen is None:
        _logger.warning(
            "Doxygen not found on PATH: the API reference has no content", type="doxygen"
        )
        return

    doxygen_dir.mkdir(parents=True, exist_ok=True)
    # "doxygen -" reads the configuration from stdin; the later OUTPUT_DIRECTORY overrides any
    # earlier one.
    doxyfile = (_DOCS_DIR / "Doxyfile").read_text(encoding="utf-8")
    doxyfile += f"\nOUTPUT_DIRECTORY = \"{doxygen_dir.as_posix()}\"\n"
    try:
        result = subprocess.run(
            [doxygen, "-"],
            cwd=_DOCS_DIR,
            input=doxyfile,
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="replace",
            check=False,
        )
    except OSError as error:
        _logger.warning(f"Doxygen could not be run: {error}", type="doxygen")
        return

    _report_doxygen_warnings(result.stderr)
    if result.returncode != 0:
        _logger.warning(f"Doxygen exited with code {result.returncode}", type="doxygen")


def setup(app):
    app.connect("config-inited", run_doxygen)
