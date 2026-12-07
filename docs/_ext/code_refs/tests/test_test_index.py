from pathlib import Path

from code_refs.test_index import build_test_index

from .fixture import RepoTestCase, needs_doxygen

TEST_THING_CPP = """\
/**
 * @file
 * Tests for Thing.
 */
#include "support/fake_thing.h"

namespace {
    /// The answer.
    const int ANSWER = 42;

    /** Returns twice @p value. */
    int twice(int value) {
        return value * 2;
    }

    /** Records calls, in order. */
    struct Recorder {
        int calls = 0; ///< How many calls were made.
    };
} // namespace

namespace csrt::test {
    /** Tests of Thing: counting and resetting, with a FakeThing. */
    class TestThing : public QObject {
        Q_OBJECT
    private slots:
        void init();
        void countsUp();
        void resetsToZero();

    private:
        int helperCount() const;
        int m_count = 0; ///< The count under test.
    };

    /** Runs before each case: sets the count to zero. */
    void TestThing::init() {
        m_count = 0;
    }

    /** Counting adds one to `m_count`, as csrt::test::FakeThing::poke() does for @p times. */
    void TestThing::countsUp() {
        m_count += 1;
    }

    /** Resetting returns the count to zero. */
    void TestThing::resetsToZero() {
        m_count = 0;
    }

    /** Returns the count, for the cases. */
    int TestThing::helperCount() const {
        return m_count;
    }
} // namespace csrt::test
"""

FAKE_THING_H = """\
/**
 * @file
 * A fake thing for tests.
 */
#pragma once

namespace csrt::test {
    /** A thing that counts pokes. */
    class FakeThing {
    public:
        /**
         * Pokes the thing.
         *
         * @param times How many pokes.
         * @returns The new count.
         */
        int poke(int times);

        int pokes = 0; ///< How many pokes so far.

    private:
        int m_hidden = 0; ///< Kept off the index.
    };
} // namespace csrt::test
"""

CMAKE_LISTS = """\
create_test(test_thing
    SOURCES domain/test_thing.cpp support/fake_thing.h
    LIBS csrt_domain
)
"""


@needs_doxygen
class TestIndexTest(RepoTestCase):
    def setUp(self):
        super().setUp()
        # The fixture's own test file sits directly in tests/, outside any layer folder.
        (self.root / "tests" / "test_widget.cpp").unlink()
        self.write("tests/domain/test_thing.cpp", TEST_THING_CPP)
        self.write("tests/support/fake_thing.h", FAKE_THING_H)
        self.write("tests/CMakeLists.txt", CMAKE_LISTS)

    def build(self):
        self.index()
        return build_test_index(Path(self._temp.name) / "index" / "xml", self.root)

    def suite(self, test_index):
        self.assertEqual(len(test_index.suites), 1)
        return test_index.suites[0]

    @staticmethod
    def text(description):
        return " / ".join("".join(text for _, text in paragraph) for paragraph in description)

    def test_suite_has_its_layer_ctest_and_description(self):
        suite = self.suite(self.build())
        self.assertEqual(suite.name, "csrt::test::TestThing")
        self.assertEqual(suite.layer, "domain")
        self.assertEqual(suite.file, "tests/domain/test_thing.cpp")
        self.assertEqual(suite.ctest, "test_thing")
        self.assertEqual(self.text(suite.description),
                         "Tests of Thing: counting and resetting, with a FakeThing.")

    def test_cases_are_in_declaration_order_with_their_comments(self):
        suite = self.suite(self.build())
        self.assertEqual([row.name for row in suite.cases], ["countsUp", "resetsToZero"])
        self.assertEqual(self.text(suite.cases[1].description),
                         "Resetting returns the count to zero.")

    def test_comment_on_the_definition_is_used(self):
        suite = self.suite(self.build())
        self.assertIn("Counting adds one", self.text(suite.cases[0].description))

    def test_hooks_and_fields_are_setup(self):
        suite = self.suite(self.build())
        self.assertEqual([row.signature for row in suite.setup], ["init()", "int m_count"])
        self.assertEqual(self.text(suite.setup[0].description),
                         "Runs before each case: sets the count to zero.")

    def test_file_local_items_and_private_methods_are_helpers(self):
        suite = self.suite(self.build())
        signatures = [row.signature for row in suite.helpers]
        self.assertEqual(signatures[:4], [
            "const int ANSWER",
            "int twice(int value)",
            "struct Recorder",
            "int Recorder::calls",
        ])
        self.assertIn("int helperCount() const", signatures)
        self.assertEqual(self.text(suite.helpers[1].description), "Returns twice value.")

    def test_names_become_code_and_plain_words_stay_text(self):
        suite = self.suite(self.build())
        runs = suite.cases[0].description[0]
        code = [text for kind, text in runs if kind == "code"]
        self.assertEqual(code, ["m_count", "csrt::test::FakeThing::poke()", "times"])
        class_runs = suite.description[0]
        self.assertIn(("code", "FakeThing"), class_runs)
        self.assertFalse(any(kind == "code" and "Thing:" in text for kind, text in class_runs))

    def test_param_and_returns_become_paragraphs(self):
        (entry,) = self.build().support
        poke = next(row for row in entry.members if row.name == "poke")
        self.assertEqual(poke.signature, "int poke(int times)")
        self.assertEqual(poke.description[1][0], ("strong", "times:"))
        self.assertEqual(self.text(poke.description),
                         "Pokes the thing. / times: How many pokes. / Returns: The new count.")

    def test_support_entry_is_named_after_its_only_class(self):
        (entry,) = self.build().support
        self.assertEqual(entry.title, "FakeThing")
        self.assertEqual(entry.header, "tests/support/fake_thing.h")
        self.assertEqual(self.text(entry.description), "A thing that counts pokes.")
        self.assertEqual([row.name for row in entry.members], ["poke", "pokes"])

    def test_uses_and_used_by_link_both_ways(self):
        test_index = self.build()
        self.assertEqual(self.suite(test_index).uses, ["tests/support/fake_thing.h"])
        self.assertEqual(test_index.support[0].used_by, ["TestThing"])

    def test_a_documented_tree_has_no_problems(self):
        test_index = self.build()
        self.assertEqual(test_index.problems, [])
        self.assertIn("tests/CMakeLists.txt", test_index.files)
        self.assertIn("tests/domain/test_thing.cpp", test_index.files)

    def test_undocumented_case_and_helper_are_reported(self):
        self.replace("tests/domain/test_thing.cpp",
                     "    /** Resetting returns the count to zero. */\n", "")
        self.replace("tests/domain/test_thing.cpp", "    /// The answer.\n", "")
        messages = [problem.message for problem in self.build().problems]
        self.assertIn("test case resetsToZero has no doc comment", messages)
        self.assertIn("helper ANSWER has no doc comment", messages)

    def test_test_without_create_test_is_reported(self):
        self.write("tests/CMakeLists.txt", "# no tests\n")
        test_index = self.build()
        self.assertIsNone(self.suite(test_index).ctest)
        self.assertRegex(test_index.problems[0].message, "has no create_test")

    def test_create_test_of_a_missing_file_is_reported(self):
        self.write("tests/CMakeLists.txt",
                   CMAKE_LISTS + "create_test(test_gone\n    SOURCES domain/test_gone.cpp\n)\n")
        messages = [problem.message for problem in self.build().problems]
        self.assertEqual(messages,
                         ["create_test() names tests/domain/test_gone.cpp, which doesn't exist"])

    def test_test_outside_a_layer_folder_is_reported(self):
        self.write("tests/misc/test_other.cpp", "namespace csrt::test { class TestOther {}; }\n")
        problems = self.build().problems
        self.assertEqual([problem.file for problem in problems], ["tests/misc/test_other.cpp"])
        self.assertRegex(problems[0].message, "not in a layer folder")
