"""The checks on a page's front matter: its `type`, `status` and `superseded-by`, and its home.

Plain Python with no Sphinx, so the tests run without a build. Each problem is one message that
names the rule broken and how to fix it.
"""

import posixpath
import re

from .types import BY_KEY, OVERVIEW, PLANNED_STATUSES, SUPERSEDED, TYPES

_ADR = re.compile(r"^adr/\d{4}-")
_RULES = f"see {OVERVIEW}.md#front-matter-and-statuses"
_TYPES = f"see {OVERVIEW}.md#page-types"


def is_adr(docname):
    """Whether the page is an ADR, which has no front matter: its metadata list is its status."""
    return bool(_ADR.match(docname))


def superseded_docname(docname, path):
    """The docname a `superseded-by` path names, resolved relative to the page `docname`.

    Returns None when the path leads out of the site's source folder.
    """
    resolved = posixpath.normpath(posixpath.join(posixpath.dirname(docname), path))
    if resolved.startswith("../") or resolved == ".." or posixpath.isabs(resolved):
        return None
    return resolved.removesuffix(".md")


def _type_problems(metadata):
    """The problems with the page's `type`, and its type if the type is valid."""
    keys = ", ".join(page_type.key for page_type in TYPES)
    if "type" not in metadata:
        return [f"page has no 'type' in its front matter: add one of {keys} ({_TYPES})"], None
    page_type = BY_KEY.get(metadata["type"])
    if page_type is None:
        return [f"page type {metadata['type']!r} is not a page type: use one of {keys}"
                f" ({_TYPES})"], None
    return [], page_type


def _status_problems(page_type, metadata):
    """The problems with the page's `status` for its type."""
    status = metadata.get("status")
    if page_type.statuses is None:
        if status is None:
            return []
        return [f"page type {page_type.key!r} has no statuses: remove 'status: {status}'"
                f" ({_RULES})"]
    values = ", ".join(page_type.statuses.values)
    if status is None:
        return [f"page type {page_type.key!r} needs a 'status' in the front matter: add one of"
                f" {values} ({_RULES})"]
    if status not in page_type.statuses.values:
        return [f"status {status!r} is not a status of page type {page_type.key!r}: use one of"
                f" {values} ({_RULES})"]
    return []


def _superseded_by_problems(docname, metadata, all_docnames):
    """The problems with the page's `superseded-by`, given its status."""
    status = metadata.get("status")
    path = metadata.get("superseded-by")
    if status == SUPERSEDED and path is None:
        return [f"a superseded page names its replacement: add 'superseded-by:' with the"
                f" replacement page's path relative to this page ({_RULES})"]
    if status != SUPERSEDED and path is not None:
        return [f"only a superseded page has 'superseded-by': remove it, or set"
                f" 'status: superseded' ({_RULES})"]
    if path is not None and superseded_docname(docname, path) not in all_docnames:
        return [f"superseded-by {path!r} names no page: give the replacement page's path"
                f" relative to this page ({_RULES})"]
    return []


def _home_problems(docname, page_type):
    """The problem with the page's place, if it is outside its type's home."""
    if page_type.home.contains(docname):
        return []
    return [f"a page of type {page_type.key!r} lives in {page_type.home.describe()}: move the page"
            f" there, or change its type ({_TYPES})"]


def problems(docname, metadata, all_docnames):
    """Every problem with one page's front matter and place, as messages; ADRs are skipped.

    `metadata` is the page's front matter (Sphinx's `env.metadata[docname]`) and `all_docnames`
    every page of the site, to resolve `superseded-by`.
    """
    if is_adr(docname):
        return []
    found, page_type = _type_problems(metadata)
    if page_type is None:
        return found
    found += _status_problems(page_type, metadata)
    found += _superseded_by_problems(docname, metadata, all_docnames)
    found += _home_problems(docname, page_type)
    return found


def planned_problem(metadata):
    """The problem with a {planned} section on a page with this front matter, or None."""
    status = metadata.get("status")
    if status in PLANNED_STATUSES:
        return None
    allowed = " or ".join(repr(value) for value in PLANNED_STATUSES)
    shown = f"'status: {status}'" if status is not None else "no status"
    return (f"{{planned}} marks a section of a page whose status is {allowed}, but this page has"
            f" {shown}: remove the marker, or change the page's status ({_RULES})")
