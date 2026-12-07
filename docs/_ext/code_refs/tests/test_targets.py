from code_refs.targets import TargetError, resolve

from .fixture import RepoTestCase, needs_doxygen


class MarkerTargetTest(RepoTestCase):
    def test_marker_region_resolves(self):
        resolved = resolve("src/demo/widget.cpp#clamp-width", self.root, None)
        self.assertEqual(resolved.kind, "marker")
        self.assertEqual(resolved.key, "src/demo/widget.cpp#clamp-width")
        self.assertIn("m_size = width < 0", resolved.text)
        self.assertRegex(resolved.hash, r"^[0-9a-f]{12}$")

    def test_hash_covers_only_the_region(self):
        before = resolve("src/demo/widget.cpp#clamp-width", self.root, None).hash
        self.replace("src/demo/widget.cpp", "return m_size;", "return -m_size;")
        self.assertEqual(before, resolve("src/demo/widget.cpp#clamp-width", self.root, None).hash)
        self.replace("src/demo/widget.cpp", "width < 0 ? 0", "width < 1 ? 1")
        self.assertNotEqual(before,
                            resolve("src/demo/widget.cpp#clamp-width", self.root, None).hash)

    def test_missing_marker_fails(self):
        with self.assertRaisesRegex(TargetError, "no start marker"):
            resolve("src/demo/widget.cpp#no-such-region", self.root, None)

    def test_unterminated_marker_fails(self):
        self.replace("src/demo/widget.cpp", "// [/docs: clamp-width]\n", "")
        with self.assertRaisesRegex(TargetError, "no end marker"):
            resolve("src/demo/widget.cpp#clamp-width", self.root, None)

    def test_duplicated_marker_fails(self):
        self.replace("src/demo/widget.cpp", "return m_size;",
                     "// [docs: clamp-width]\n        return m_size;")
        with self.assertRaisesRegex(TargetError, "more than once"):
            resolve("src/demo/widget.cpp#clamp-width", self.root, None)

    def test_marker_in_missing_file_fails(self):
        with self.assertRaisesRegex(TargetError, "does not exist"):
            resolve("src/demo/nothing.cpp#clamp-width", self.root, None)


class PathTargetTest(RepoTestCase):
    def test_existing_paths_resolve_without_a_hash(self):
        for path in ("src/demo/", "src/demo/widget.h"):
            resolved = resolve(path, self.root, None)
            self.assertEqual(resolved.kind, "path")
            self.assertIsNone(resolved.hash)

    def test_missing_path_fails(self):
        with self.assertRaisesRegex(TargetError, "does not exist"):
            resolve("src/demo/gone.h", self.root, None)

    def test_path_outside_the_repo_fails(self):
        with self.assertRaisesRegex(TargetError, "without \\.\\."):
            resolve("src/../../outside.h", self.root, None)


@needs_doxygen
class SymbolTargetTest(RepoTestCase):
    def setUp(self):
        super().setUp()
        self.symbols = self.index()

    def test_short_suffix_resolves_to_the_qualified_name(self):
        resolved = resolve("Widget::size", self.root, self.symbols)
        self.assertEqual(resolved.kind, "symbol")
        self.assertEqual(resolved.key, "demo::gui::Widget::size")
        self.assertIn("return m_size;", resolved.text)

    def test_call_arguments_are_ignored(self):
        self.assertEqual(resolve("Widget::size()", self.root, self.symbols).key,
                         "demo::gui::Widget::size")

    def test_ambiguous_suffix_fails(self):
        with self.assertRaisesRegex(TargetError, "ambiguous"):
            resolve("resize", self.root, self.symbols)

    def test_unknown_symbol_fails(self):
        with self.assertRaisesRegex(TargetError, "no symbol"):
            resolve("Widget::rotate", self.root, self.symbols)

    def test_overloads_hash_together(self):
        before = resolve("Widget::resize", self.root, self.symbols).hash
        self.replace("src/demo/widget.cpp", "width * height", "width + height")
        after = resolve("Widget::resize", self.root, self.index()).hash
        self.assertNotEqual(before, after)

    def test_signal_without_body_hashes_its_declaration(self):
        resolved = resolve("Widget::changed", self.root, self.symbols)
        self.assertIn("declaration only", resolved.text)
        self.replace("src/demo/widget.h", "void changed();", "void changed(int size);")
        self.assertNotEqual(resolved.hash,
                            resolve("Widget::changed", self.root, self.index()).hash)

    def test_test_case_resolves_by_its_name(self):
        resolved = resolve("widgetStartsEmpty", self.root, self.symbols)
        self.assertEqual(resolved.key, "demo::test::TestWidget::widgetStartsEmpty")
        self.assertEqual(resolved.files, ("tests/test_widget.cpp",))

    def test_definitions_fold_into_one_qualified_symbol(self):
        # The .cpp definitions must not add a second, shorter-named Widget::size.
        self.assertEqual(self.symbols.candidates("size"), ["demo::gui::Widget::size"])

    def test_free_function_in_a_string_edit_changes_the_hash(self):
        before = resolve("homePage", self.root, self.symbols).hash
        self.replace("src/demo/widget.cpp", "example.org/path", "example.org/other")
        self.assertNotEqual(before, resolve("homePage", self.root, self.index()).hash)
