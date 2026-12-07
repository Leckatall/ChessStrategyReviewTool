"""A small fake repository for the tests: two C++ files, a test file and a design page."""

import shutil
import tempfile
import textwrap
import unittest
from pathlib import Path

DOXYFILE_INDEX = Path(__file__).resolve().parents[3] / "Doxyfile.index"

WIDGET_H = """\
#pragma once
#include <string>

namespace demo::gui {
    /** A widget with a size. */
    class Widget {
    public:
        int size() const;
        void resize(int width);
        void resize(int width, int height);

    signals:
        void changed();

    private:
        int m_size = 0;
    };

    class Gadget {
    public:
        void resize(int width) { m_width = width; }

    private:
        int m_width = 0;
    };
} // namespace demo::gui
"""

WIDGET_CPP = """\
#include "widget.h"

namespace demo::gui {
    int Widget::size() const {
        return m_size;
    }

    void Widget::resize(int width) {
        // [docs: clamp-width]
        m_size = width < 0 ? 0 : width;
        // [/docs: clamp-width]
    }

    void Widget::resize(int width, int height) {
        m_size = width * height;
    }

    const char *homePage() {
        return "https://example.org/path";
    }
} // namespace demo::gui
"""

TEST_CPP = """\
namespace demo::test {
    class TestWidget {
    private slots:
        void widgetStartsEmpty();
    };

    void TestWidget::widgetStartsEmpty() {
        int size = 0;
    }
} // namespace demo::test
"""

PAGE = """\
# Widget

The widget's {cref}`Widget::size` starts at zero.

:::{depends} src/demo/widget.cpp#clamp-width
A negative width is clamped to zero.
:::
"""


def has_doxygen():
    return shutil.which("doxygen") is not None


needs_doxygen = unittest.skipUnless(has_doxygen(), "Doxygen is not on PATH")


class RepoTestCase(unittest.TestCase):
    """Gives each test a fresh fake repository in `self.root`."""

    def setUp(self):
        self._temp = tempfile.TemporaryDirectory(prefix="code-refs-test-")
        self.root = Path(self._temp.name) / "repo"
        self.write("src/demo/widget.h", WIDGET_H)
        self.write("src/demo/widget.cpp", WIDGET_CPP)
        self.write("tests/test_widget.cpp", TEST_CPP)
        self.write("docs/design/widget.md", PAGE)
        (self.root / "docs" / "Doxyfile.index").write_bytes(DOXYFILE_INDEX.read_bytes())

    def tearDown(self):
        self._temp.cleanup()

    def write(self, rel, text):
        path = self.root / rel
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(textwrap.dedent(text), encoding="utf-8", newline="\n")
        return path

    def replace(self, rel, old, new):
        path = self.root / rel
        text = path.read_text(encoding="utf-8")
        self.assertIn(old, text)
        path.write_text(text.replace(old, new, 1), encoding="utf-8", newline="\n")

    def index(self):
        from code_refs.index import build_index

        return build_index(self.root, Path(self._temp.name) / "index")
