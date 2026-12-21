"""Builds a small Sphinx project with the site's diagram settings from docs/conf.py and checks the
parts of them that docs_build can't: the fonts named in docs/diagram.toml reach the built site,
and the figures follow the site theme's light and dark attribute."""

import io
import re
import runpy
import tempfile
import unittest
from pathlib import Path, PurePosixPath

from sphinx.application import Sphinx
from sphinx.util.docutils import docutils_namespace, patch_docutils

_DOCS = Path(__file__).resolve().parents[2]
_SETTINGS = runpy.run_path(str(_DOCS / "conf.py"))

# The site's other extensions need Doxygen and the code index, so the project loads only these.
_EXTENSIONS = ["myst_parser", "dsl_diagram.sphinx"]
_COPIED = ("myst_enable_extensions", "html_theme", "html_theme_options", "diagram_providers",
           "diagram_scheme_attribute")

# A page in a subfolder, so the font links have to climb back to the site root.
_PAGE = """\
# Example

```{diagram}
:alt: A calls B.

a = component "A"
b = component "B"
a -> b "Calls"
```
"""


def _conf():
    """A conf.py with the site's settings, its diagram theme given by absolute path."""
    lines = [f"extensions = {_EXTENSIONS!r}"]
    lines += [f"{name} = {_SETTINGS[name]!r}" for name in _COPIED]
    lines.append(f"diagram_config = {str(_DOCS / _SETTINGS['diagram_config'])!r}")
    lines.append('suppress_warnings = ["toc.not_included"]')
    return "\n".join(lines) + "\n"


class SiteDiagramTest(unittest.TestCase):
    """Builds one diagram page to HTML with the site's settings."""

    @classmethod
    def setUpClass(cls):
        temp = tempfile.TemporaryDirectory(prefix="diagram-test-")
        cls.addClassCleanup(temp.cleanup)
        root = Path(temp.name)
        src = root / "src"
        cls.out = root / "out"
        for rel, text in {"index.md": "# Home\n", "design/example.md": _PAGE}.items():
            path = src / rel
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(text, encoding="utf-8", newline="\n")
        (src / "conf.py").write_text(_conf(), encoding="utf-8")
        warnings = io.StringIO()
        with patch_docutils(src), docutils_namespace():
            Sphinx(src, src, cls.out, root / "doctrees", "html", status=None, warning=warnings,
                   freshenv=True).build()
        cls.html = (cls.out / "design" / "example.html").read_text(encoding="utf-8")
        if "<svg" not in cls.html:
            raise AssertionError(warnings.getvalue() or "No diagram SVG in the built page")

    def test_font_links_reach_copies_of_the_tracked_faces(self):
        urls = set(re.findall(r'url\("([^"]+\.ttf)"\)', self.html))
        self.assertEqual({PurePosixPath(url).name for url in urls},
                         {"Lato-Regular.ttf", "Lato-Bold.ttf"})
        for url in urls:
            served = (self.out / "design" / url).resolve()
            tracked = _DOCS / "fonts" / PurePosixPath(url).name
            self.assertEqual(served.read_bytes(), tracked.read_bytes(), url)
            self.assertTrue((served.parent / "OFL.txt").is_file(), url)

    def test_follows_the_page_theme_attribute(self):
        svg = re.search(r'<div class="dsl-diagram".*?(<svg.*?</svg>)', self.html, re.DOTALL)[1]
        attribute = _SETTINGS["diagram_scheme_attribute"]
        for value in ("light", "dark"):
            self.assertIn(f'[{attribute}="{value}"]', svg)


if __name__ == "__main__":
    unittest.main()
