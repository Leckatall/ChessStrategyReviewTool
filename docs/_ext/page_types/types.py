"""The page types: the single source of truth for the checks and the {page-type-table} directive.

One record per row of the page-types table in
docs/conventions/documentation/documentation-conventions.md, in the same order: the type's
front-matter key, its name, its home, its statuses with the notes they render, and the page that
governs it.
"""

from dataclasses import dataclass

OVERVIEW = "conventions/documentation/documentation-conventions"
"""The overview page: it defines the front-matter mechanism and the one-page types."""

SUPERSEDED = "superseded"
"""The status that needs a `superseded-by` page."""

PLANNED_STATUSES = ("proposed", "partly built")
"""The statuses of the pages that may hold a {planned} section."""

PLANNED_TEXT = "This section describes code that isn't written yet."
"""The text of a {planned} note, after its bold "Planned: <stage>." lead."""


@dataclass(frozen=True)
class Home:
    """Where pages of a type live: under a folder, at one exact page, or anywhere.

    `kind` is "folder", "page" or "anywhere"; `path` is a docname prefix ending in `/` for a
    folder and a docname for a page.
    """

    kind: str
    path: str = ""

    @classmethod
    def folder(cls, prefix):
        """Every page under `prefix` (`design/features/`), subfolders included."""
        return cls("folder", prefix)

    @classmethod
    def page(cls, docname):
        """Exactly the page `docname` (`index`)."""
        return cls("page", docname)

    @classmethod
    def anywhere(cls):
        """Any page of the site."""
        return cls("anywhere")

    def contains(self, docname):
        """Whether the page `docname` is in this home."""
        if self.kind == "folder":
            return docname.startswith(self.path)
        if self.kind == "page":
            return docname == self.path
        return True

    def describe(self):
        """The home as pages write it: `design/features/`, `index.md` or "any folder"."""
        if self.kind == "folder":
            return self.path
        if self.kind == "page":
            return f"{self.path}.md"
        return "any folder"


@dataclass(frozen=True)
class Statuses:
    """The statuses of a type, in order, and the note each one renders after the page title.

    `notes` maps a status to the text after its bold "Status: <status>." lead; `silent` lists the
    statuses that render no note. Together they cover `values`.
    """

    values: tuple[str, ...]
    silent: tuple[str, ...]
    notes: dict[str, str]

    def __post_init__(self):
        if set(self.values) != set(self.silent) | set(self.notes) or set(self.silent) & set(
                self.notes):
            raise ValueError("every status renders either a note or none")


DESIGN_STATUSES = Statuses(
    values=("proposed", "partly built", "built", "superseded", "withdrawn"),
    silent=("built",),
    notes={
        "proposed": "This design isn't built yet.",
        "partly built": "Sections marked as planned describe code that isn't written yet.",
        "superseded": "This page is kept as a record.",
        "withdrawn": "This design won't be built. The page is kept as a record.",
    },
)
"""Feature design, component design and specification pages."""

REQUIREMENTS_STATUSES = Statuses(
    values=("proposed", "accepted", "implemented", "superseded", "withdrawn"),
    silent=("implemented",),
    notes={
        "proposed": "These requirements are put forward for review and aren't agreed yet.",
        "accepted": "These requirements are agreed and steer the work, but aren't all built yet.",
        "superseded": "This page is kept as a record.",
        "withdrawn": "These requirements were dropped. The page is kept as a record.",
    },
)
"""Requirements pages."""


@dataclass(frozen=True)
class PageType:
    """One page type: the front-matter `type` value `key`, and what goes with it.

    `statuses` is None for a type without statuses. The type's rules are on the page `governing`
    (a docname), in its section `anchor` when the type has no page of its own.
    """

    key: str
    name: str
    home: Home
    statuses: Statuses | None
    governing: str
    anchor: str | None = None


def _convention(name):
    """The docname of a page of the Writing documentation group."""
    return f"conventions/documentation/{name}"


TYPES = (
    PageType("product-overview", "Product overview", Home.page("index"), None, OVERVIEW,
             "product-overview"),
    PageType("roadmap", "Roadmap", Home.folder("product/"), None, OVERVIEW, "roadmap"),
    PageType("glossary", "Glossary", Home.page("glossary"), None, OVERVIEW, "glossary"),
    PageType("group", "Group page", Home.anywhere(), None, OVERVIEW, "group-pages"),
    PageType("requirements", "Requirements", Home.folder("requirements/"), REQUIREMENTS_STATUSES,
             _convention("requirements-pages")),
    PageType("architecture", "Architecture", Home.folder("architecture/"), None,
             _convention("architecture-pages")),
    PageType("feature-design", "Feature design", Home.folder("design/features/"), DESIGN_STATUSES,
             _convention("feature-design-pages")),
    PageType("component-design", "Component design", Home.folder("design/components/"),
             DESIGN_STATUSES, _convention("component-design-pages")),
    PageType("specification", "Specification", Home.folder("design/specifications/"),
             DESIGN_STATUSES, _convention("specification-pages")),
    PageType("test-strategy", "Test strategy", Home.folder("testing/"), None,
             _convention("test-documentation"), "test-strategy"),
    PageType("test-index", "Test index", Home.folder("testing/"), None,
             _convention("test-documentation"), "test-index"),
    PageType("convention", "Convention", Home.folder("conventions/"), None,
             _convention("convention-pages")),
    PageType("api-reference", "API reference", Home.folder("api/"), None,
             _convention("api-reference-pages")),
)
"""Every page type, in the order of the page-types table."""

BY_KEY = {page_type.key: page_type for page_type in TYPES}
"""The page types by their front-matter `type` value."""
