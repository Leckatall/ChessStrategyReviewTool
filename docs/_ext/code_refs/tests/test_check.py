import contextlib
import io
import subprocess
from unittest import mock

from code_refs.check import Resolver, resolve_problems, stale_problems
from code_refs.cli import main, run_check, run_stamp, run_stamp_all, write_stamp
from code_refs.pages import scan_page

from .fixture import RepoTestCase, needs_doxygen

PAGE_PATH = "docs/design/widget.md"
REGION = "src/demo/widget.cpp#clamp-width"
SIZE = "demo::gui::Widget::size"


@needs_doxygen
class ResolveProblemsTest(RepoTestCase):
    def problems(self, text, rel=PAGE_PATH):
        path = self.write(rel, text)
        page = scan_page(path, self.root)
        return [str(problem) for problem in resolve_problems(page, Resolver(self.root,
                                                                            self.index()))]

    def test_resolved_page_has_no_problems(self):
        self.assertEqual(self.problems((self.root / PAGE_PATH).read_text(encoding="utf-8")), [])

    def test_unresolved_reference_is_reported_at_its_line(self):
        problems = self.problems("# Page\n\nSee {cref}`Widget::rotate`.\n")
        self.assertEqual(len(problems), 1)
        self.assertTrue(problems[0].startswith(f"{PAGE_PATH}:3: unresolved reference"))

    def test_bare_code_naming_code_is_reported_on_a_design_page(self):
        problems = self.problems(
            "# Page\n\n`Widget`, `size()`, `src/demo/widget.h`, `hello`, `:/chess/w_pawn.svg`,"
            " `ctest`.\n\n```cpp\nWidget w;\n```\n"
        )
        self.assertEqual(len(problems), 3)
        self.assertTrue(all("names code" in problem for problem in problems))

    def test_bare_code_is_allowed_outside_design_pages(self):
        self.assertEqual(self.problems("# Page\n\n`Widget`\n", rel="docs/other/page.md"), [])

    def test_unused_stamp_is_reported(self):
        problems = self.problems("---\ncode-refs:\n  demo::gui::Gadget: 0123456789ab\n---\n"
                                 "# Page\n\nNothing referenced.\n")
        self.assertEqual(len(problems), 1)
        self.assertIn("no reference on this page uses it", problems[0])


class WriteStampTest(RepoTestCase):
    def test_stamp_keeps_the_page_key_order_and_sorts_the_stamps(self):
        path = self.write(PAGE_PATH, "---\ntype: feature-design\nstatus: partly built\n"
                                     "code-refs:\n  demo::gui::Widget::size: 0123456789ab\n---\n"
                                     "# Widget\n")
        write_stamp(path, REGION, "ba9876543210")
        self.assertEqual(path.read_text(encoding="utf-8"),
                         "---\ntype: feature-design\nstatus: partly built\ncode-refs:\n"
                         f"  {SIZE}: 0123456789ab\n  {REGION}: ba9876543210\n---\n# Widget\n")

    def test_new_stamps_block_goes_after_the_existing_keys(self):
        path = self.write(PAGE_PATH, "---\ntype: feature-design\nstatus: built\n---\n# Widget\n")
        write_stamp(path, SIZE, "0123456789ab")
        self.assertEqual(path.read_text(encoding="utf-8"),
                         "---\ntype: feature-design\nstatus: built\ncode-refs:\n"
                         f"  {SIZE}: 0123456789ab\n---\n# Widget\n")


@needs_doxygen
class StampAndCheckTest(RepoTestCase):
    def check(self, staged=False):
        output = io.StringIO()
        with contextlib.redirect_stdout(output):
            status = run_check(self.root, staged=staged)
        return status, output.getvalue()

    def stamp(self, target):
        output = io.StringIO()
        with contextlib.redirect_stdout(output), contextlib.redirect_stderr(output):
            status = run_stamp(self.root, self.root / PAGE_PATH, target)
        return status, output.getvalue()

    def stamp_all(self):
        for target in (SIZE, REGION):
            self.assertEqual(self.stamp(target)[0], 0)

    def test_unstamped_targets_fail_the_check(self):
        status, output = self.check()
        self.assertEqual(status, 1)
        self.assertIn(f"{SIZE} is not stamped", output)
        self.assertIn(f"{REGION} is not stamped", output)

    def test_stamping_every_target_passes_the_check(self):
        self.stamp_all()
        self.assertEqual(self.check(), (0, ""))

    def test_stamp_prints_one_line_and_writes_the_stamp(self):
        status, output = self.stamp(REGION)
        self.assertEqual(status, 0)
        self.assertIn(f"{PAGE_PATH}: {REGION} is not stamped (lines ", output)
        self.assertNotIn("m_size = width < 0", output)
        self.assertIn("Stamped.", output)
        page_text = (self.root / PAGE_PATH).read_text(encoding="utf-8")
        self.assertTrue(page_text.startswith("---\ncode-refs:\n"))
        self.assertIn("# Widget", page_text)

    def test_stamp_reads_no_input(self):
        output = io.StringIO()
        with mock.patch("sys.stdin", io.StringIO("")), contextlib.redirect_stdout(output):
            status = main(["--root", str(self.root), "stamp", str(self.root / PAGE_PATH), REGION])
        self.assertEqual(status, 0)
        self.assertNotIn(REGION, self.check()[1])

    def test_code_edit_in_a_region_expires_its_stamp_and_lists_the_lines(self):
        self.stamp_all()
        self.replace("src/demo/widget.cpp", "width < 0 ? 0", "width < 1 ? 1")
        status, output = self.check()
        self.assertEqual(status, 1)
        # The page's lines 5-7, moved down by the 6-line front matter the stamps added.
        self.assertIn(f"{REGION} changed since it was stamped: review lines 11-13", output)
        self.assertIn("then run uv run scripts/doc-refs.py stamp", output)
        self.assertNotIn(SIZE, output)

    def test_comment_only_edit_keeps_the_stamp(self):
        self.stamp_all()
        self.replace("src/demo/widget.cpp", "m_size = width < 0 ? 0 : width;",
                     "// Negative widths become zero.\n        m_size = width < 0 ? 0 :   width;")
        self.assertEqual(self.check(), (0, ""))

    def test_stamp_refuses_a_target_the_page_does_not_use(self):
        status, output = self.stamp("Gadget")
        self.assertEqual(status, 1)
        self.assertIn("no reference", output)

    def test_stamp_refuses_a_path(self):
        self.write(PAGE_PATH, "# Page\n\nSee {cref}`src/demo/`.\n")
        status, output = self.stamp("src/demo/")
        self.assertEqual(status, 1)
        self.assertIn("never stamped", output)

    def test_staged_check_sees_only_staged_changes(self):
        git = ["git", "-c", "core.autocrlf=false"]
        subprocess.run([*git, "init", "-q"], cwd=self.root, check=True)
        self.stamp_all()
        subprocess.run([*git, "add", "-A"], cwd=self.root, check=True)
        self.assertEqual(self.check(staged=True)[0], 0)

        self.replace("src/demo/widget.cpp", "width < 0 ? 0", "width < 1 ? 1")
        self.assertEqual(self.check(staged=True)[0], 0)
        self.assertEqual(self.check()[0], 1)

        subprocess.run([*git, "add", "-A"], cwd=self.root, check=True)
        status, output = self.check(staged=True)
        self.assertEqual(status, 1)
        self.assertIn("in the staged tree", output)

    def stamp_every(self, page=None):
        output = io.StringIO()
        with contextlib.redirect_stdout(output), contextlib.redirect_stderr(output):
            status = run_stamp_all(self.root, page)
        return status, output.getvalue()

    def test_stamp_all_lists_and_stamps_every_pending_target(self):
        status, output = self.stamp_every()
        self.assertEqual(status, 0)
        self.assertIn(f"{PAGE_PATH}: {SIZE} is not stamped", output)
        self.assertIn(f"{PAGE_PATH}: {REGION} is not stamped", output)
        self.assertIn("Stamped 2 target(s).", output)
        self.assertEqual(self.check(), (0, ""))

    def test_stamp_all_restamps_only_expired_targets(self):
        self.stamp_all()
        self.replace("src/demo/widget.cpp", "width < 0 ? 0", "width < 1 ? 1")
        status, output = self.stamp_every(page=self.root / PAGE_PATH)
        self.assertEqual(status, 0)
        self.assertIn(f"{REGION} changed since it was stamped", output)
        self.assertNotIn(SIZE, output)
        self.assertEqual(self.check(), (0, ""))

    def test_stamp_all_with_nothing_pending_writes_nothing(self):
        self.stamp_all()
        before = (self.root / PAGE_PATH).read_text(encoding="utf-8")
        status, output = self.stamp_every()
        self.assertEqual(status, 0)
        self.assertIn("Every stamp is up to date.", output)
        self.assertEqual(before, (self.root / PAGE_PATH).read_text(encoding="utf-8"))

    def test_stamp_all_skips_pages_outside_design(self):
        other = self.write("docs/other/page.md", "# Page\n\nSee {cref}`Widget::size`.\n")
        before = other.read_text(encoding="utf-8")
        self.assertEqual(self.stamp_every()[0], 0)
        self.assertEqual(before, other.read_text(encoding="utf-8"))

    def test_stale_problems_ignore_pages_outside_design(self):
        path = self.write("docs/other/page.md", "# Page\n\nSee {cref}`Widget::size`.\n")
        page = scan_page(path, self.root)
        self.assertEqual(stale_problems(page, Resolver(self.root, self.index())), [])
