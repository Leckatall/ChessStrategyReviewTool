"""Turns scanned pages into problems: what the docs build fails on, and what docs_refs fails on.

`resolve_problems` covers references that name nothing, malformed markup, bare inline code on a
design page and stamps no reference uses; the Sphinx build reports these. `stale_problems` covers
stamps that are missing or no longer match the code; only docs_refs and the pre-commit hook
report these, so the docs build passes while a page waits for review.
"""

from dataclasses import dataclass
from pathlib import Path

from .pages import scan_page
from .targets import TargetError, is_path, resolve

# Stamps and the bare-code rule apply to software design pages only. References on other pages
# must still resolve.
DESIGN_DIR = "docs/design/"


@dataclass(frozen=True)
class Problem:
    """A problem at a page line; prints as `path:line: message`."""

    path: str
    line: int
    message: str

    def __str__(self):
        return f"{self.path}:{self.line}: {self.message}"


class Resolver:
    """Resolves targets once each, so a target used on many lines is read and hashed once."""

    def __init__(self, root, index):
        self.root = Path(root)
        self.index = index
        self._cache = {}

    def resolve(self, target):
        """Returns the target's Resolved, or raises its TargetError again."""
        if target not in self._cache:
            try:
                self._cache[target] = resolve(target, self.root, self.index)
            except TargetError as error:
                self._cache[target] = error
        result = self._cache[target]
        if isinstance(result, TargetError):
            raise result
        return result


def is_design_page(page):
    return page.rel.startswith(DESIGN_DIR)


def hashed_targets(page, resolver):
    """Returns `{key: (Resolved, [uses])}` for the page's resolvable targets that have a hash."""
    targets = {}
    for use in page.uses:
        try:
            resolved = resolver.resolve(use.target)
        except TargetError:
            continue
        if resolved.hash is not None:
            targets.setdefault(resolved.key, (resolved, []))[1].append(use)
    return targets


def resolve_problems(page, resolver):
    """Returns the page's problems that the docs build fails on."""
    problems = [Problem(page.rel, line, message) for line, message in page.problems]
    for use in page.uses:
        try:
            resolver.resolve(use.target)
        except TargetError as error:
            problems.append(Problem(page.rel, use.first, f"unresolved reference: {error}"))
    if is_design_page(page):
        problems.extend(_bare_code_problems(page, resolver))
    used = set(hashed_targets(page, resolver))
    for key in page.stamps:
        if key not in used:
            problems.append(
                Problem(page.rel, page.stamps_line,
                        f"{key} is stamped, but no reference on this page uses it")
            )
    return problems


def _bare_code_problems(page, resolver):
    problems = []
    for code in page.inline_code:
        text = code.text.strip()
        names_code = is_path(text) or (
            resolver.index is not None and resolver.index.candidates(text)
        )
        if names_code:
            problems.append(
                Problem(page.rel, code.line,
                        f"`{text}` names code: make it a {{cref}} reference "
                        "(docs/conventions/documentation/code-references.md)")
            )
    return problems


@dataclass(frozen=True)
class PendingStamp:
    """A target on a design page whose stamp is missing (`stamp` is None) or expired."""

    key: str
    resolved: object
    uses: list
    stamp: str | None

    @property
    def state(self):
        return "is not stamped" if self.stamp is None else "changed since it was stamped"

    @property
    def line_ranges(self):
        """The page lines that rely on the target, as `5, 9-12`."""
        return ", ".join(
            str(first) if first == last else f"{first}-{last}"
            for first, last in sorted({(use.first, use.last) for use in self.uses})
        )


def pending_stamps(page, resolver):
    """Returns the design page's targets whose stamp is missing or expired, in key order."""
    if not is_design_page(page):
        return []
    return [
        PendingStamp(key, resolved, uses, page.stamps.get(key))
        for key, (resolved, uses) in sorted(hashed_targets(page, resolver).items())
        if page.stamps.get(key) != resolved.hash
    ]


def stale_problems(page, resolver):
    """Returns one problem per target whose stamp is missing or expired, naming its uses."""
    return [
        Problem(page.rel, pending.uses[0].first,
                f"{pending.key} {pending.state}: review lines {pending.line_ranges}, update the "
                f"page if it no longer matches the code, then run uv run scripts/doc-refs.py "
                f"stamp {page.rel} {pending.key}")
        for pending in pending_stamps(page, resolver)
    ]


def find_pages(root):
    """Returns every Markdown page under `root`/docs, scanned, in path order."""
    docs = Path(root) / "docs"
    return [
        scan_page(path, root)
        for path in sorted(docs.rglob("*.md"))
        if not any(part.startswith(("_", ".")) for part in path.relative_to(docs).parts)
    ]
