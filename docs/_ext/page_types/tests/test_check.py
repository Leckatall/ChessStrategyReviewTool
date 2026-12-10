import unittest

from page_types.check import is_adr, planned_problem, problems, superseded_docname
from page_types.types import BY_KEY, TYPES

DOCS = {"index", "glossary", "design/features/old", "design/features/new",
        "design/specifications/format", "requirements/editor", "requirements/editor-v2"}


def check(docname, **metadata):
    """The problems of one page with this front matter (`superseded_by` for `superseded-by`)."""
    if "superseded_by" in metadata:
        metadata["superseded-by"] = metadata.pop("superseded_by")
    return problems(docname, metadata, DOCS)


class TypeListTest(unittest.TestCase):
    def test_types_are_in_contract_order(self):
        self.assertEqual([page_type.key for page_type in TYPES], [
            "product-overview", "roadmap", "glossary", "group", "requirements", "architecture",
            "feature-design", "component-design", "specification", "test-strategy", "test-index",
            "convention", "api-reference"])

    def test_only_built_and_implemented_render_no_note(self):
        silent = {status for page_type in TYPES if page_type.statuses
                  for status in page_type.statuses.silent}
        self.assertEqual(silent, {"built", "implemented"})


class ProblemsTest(unittest.TestCase):
    def test_valid_pages_have_no_problems(self):
        self.assertEqual(check("index", type="product-overview"), [])
        self.assertEqual(check("design/features/old", type="feature-design", status="built"), [])
        self.assertEqual(check("requirements/editor", type="requirements", status="proposed"), [])
        self.assertEqual(check("architecture/sub/page", type="architecture"), [])

    def test_adr_is_skipped(self):
        self.assertTrue(is_adr("adr/0001-organise-csrt"))
        self.assertEqual(check("adr/0001-organise-csrt"), [])
        self.assertEqual(check("adr/0001-organise-csrt", type="nonsense"), [])

    def test_page_named_like_adr_outside_adr_folder_is_checked(self):
        self.assertFalse(is_adr("design/0001-page"))
        self.assertEqual(len(check("design/0001-page")), 1)

    def test_missing_type(self):
        found = check("design/features/old", status="built")
        self.assertEqual(len(found), 1)
        self.assertIn("no 'type'", found[0])
        self.assertIn("feature-design", found[0])

    def test_unknown_type(self):
        found = check("design/features/old", type="design")
        self.assertEqual(len(found), 1)
        self.assertIn("'design' is not a page type", found[0])

    def test_missing_status_on_type_with_statuses(self):
        found = check("design/features/old", type="feature-design")
        self.assertEqual(len(found), 1)
        self.assertIn("needs a 'status'", found[0])

    def test_status_on_type_without_statuses(self):
        found = check("architecture/page", type="architecture", status="built")
        self.assertEqual(len(found), 1)
        self.assertIn("has no statuses", found[0])

    def test_status_of_another_type(self):
        found = check("requirements/editor", type="requirements", status="built")
        self.assertEqual(len(found), 1)
        self.assertIn("'built' is not a status of page type 'requirements'", found[0])

    def test_superseded_page_names_an_existing_replacement(self):
        self.assertEqual(check("design/features/old", type="feature-design", status="superseded",
                               superseded_by="new.md"), [])
        self.assertEqual(check("design/features/old", type="feature-design", status="superseded",
                               superseded_by="../specifications/format.md"), [])

    def test_missing_superseded_by(self):
        found = check("design/features/old", type="feature-design", status="superseded")
        self.assertEqual(len(found), 1)
        self.assertIn("add 'superseded-by:'", found[0])

    def test_superseded_by_without_superseded_status(self):
        found = check("design/features/old", type="feature-design", status="built",
                      superseded_by="new.md")
        self.assertEqual(len(found), 1)
        self.assertIn("only a superseded page", found[0])

    def test_superseded_by_on_type_without_statuses(self):
        found = check("architecture/page", type="architecture", superseded_by="other.md")
        self.assertEqual(len(found), 1)
        self.assertIn("only a superseded page", found[0])

    def test_dangling_superseded_by(self):
        found = check("design/features/old", type="feature-design", status="superseded",
                      superseded_by="missing.md")
        self.assertEqual(len(found), 1)
        self.assertIn("names no page", found[0])

    def test_superseded_by_outside_the_site(self):
        found = check("requirements/editor", type="requirements", status="superseded",
                      superseded_by="../../README.md")
        self.assertEqual(len(found), 1)
        self.assertIn("names no page", found[0])

    def test_wrong_home(self):
        found = check("design/chessboard", type="feature-design", status="built")
        self.assertEqual(len(found), 1)
        self.assertIn("lives in design/features/", found[0])

    def test_folder_home_needs_the_whole_folder_name(self):
        self.assertEqual(len(check("apiary", type="api-reference")), 1)

    def test_exact_page_homes(self):
        self.assertEqual(check("index", type="product-overview"), [])
        self.assertEqual(check("glossary", type="glossary"), [])
        self.assertIn("lives in index.md", check("product/index", type="product-overview")[0])
        self.assertIn("lives in glossary.md", check("docs/glossary", type="glossary")[0])

    def test_group_page_lives_anywhere(self):
        self.assertEqual(check("design/software-design", type="group"), [])
        self.assertEqual(check("anything/at/all", type="group"), [])

    def test_several_problems_are_all_reported(self):
        found = check("notes/page", type="specification", status="done")
        self.assertEqual(len(found), 2)


class SupersededDocnameTest(unittest.TestCase):
    def test_resolves_relative_to_the_page(self):
        self.assertEqual(superseded_docname("design/features/old", "new.md"),
                         "design/features/new")
        self.assertEqual(superseded_docname("design/features/old", "../specifications/f.md"),
                         "design/specifications/f")
        self.assertEqual(superseded_docname("design/features/old", "./sub/new.md"),
                         "design/features/sub/new")

    def test_path_out_of_the_site_resolves_to_nothing(self):
        self.assertIsNone(superseded_docname("index", "../README.md"))
        self.assertIsNone(superseded_docname("design/old", "../../x.md"))


class PlannedProblemTest(unittest.TestCase):
    def test_allowed_on_proposed_and_partly_built_pages(self):
        self.assertIsNone(planned_problem({"type": "feature-design", "status": "proposed"}))
        self.assertIsNone(planned_problem({"type": "specification", "status": "partly built"}))

    def test_refused_on_other_statuses(self):
        self.assertIn("'status: built'",
                      planned_problem({"type": "feature-design", "status": "built"}))
        self.assertIn("no status", planned_problem({"type": "architecture"}))


class TypeRecordTest(unittest.TestCase):
    def test_component_and_specification_share_design_statuses(self):
        design = BY_KEY["feature-design"].statuses
        self.assertIs(BY_KEY["component-design"].statuses, design)
        self.assertIs(BY_KEY["specification"].statuses, design)

    def test_one_page_types_link_to_overview_sections(self):
        for key, anchor in (("product-overview", "product-overview"), ("roadmap", "roadmap"),
                            ("glossary", "glossary"), ("group", "group-pages")):
            self.assertEqual(BY_KEY[key].governing,
                             "conventions/documentation/documentation-conventions")
            self.assertEqual(BY_KEY[key].anchor, anchor)


if __name__ == "__main__":
    unittest.main()
