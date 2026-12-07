"""Finds what a page references, its stamps and its bare inline code, with page line numbers.

The page is parsed with MyST's own markdown-it parser, so the scan sees exactly the fences, roles
and inline code that the Sphinx build sees. Both the build and scripts/doc-refs.py use this scan:
they must agree on what a page references.
"""

import re
from dataclasses import dataclass, field
from pathlib import Path

import yaml
from markdown_it.renderer import RendererHTML
from myst_parser.config.main import MdParserConfig
from myst_parser.parsers.mdit import create_md_parser

STAMPS_KEY = "code-refs"

# Directives whose body is Markdown, so references inside them count. Other fenced directives
# (images, includes, diagrams) and plain code fences are never scanned for references.
_MARKDOWN_BODY_DIRECTIVES = {
    "depends",
    "note",
    "warning",
    "tip",
    "important",
    "caution",
    "attention",
    "danger",
    "error",
    "hint",
    "seealso",
    "admonition",
    "container",
    "topic",
    "sidebar",
}

_DIRECTIVE_INFO = re.compile(r"^\{(?P<name>[\w:.-]+)\}\s*(?P<argument>.*)$")
_TITLED_TARGET = re.compile(r"^(?P<title>.+?)\s+<(?P<target>[^<>]+)>$", re.DOTALL)
_OPTION = re.compile(r"^:(?P<name>[\w-]+):\s*(?P<value>.*)$")
_START_MARKER = re.compile(r"^\[docs: (?P<name>[\w-]+)\]$")
_END_MARKER = re.compile(r"^\[/docs: (?P<name>[\w-]+)\]$")

_parser = None


def _md():
    global _parser
    if _parser is None:
        config = MdParserConfig(enable_extensions={"colon_fence", "deflist"})
        _parser = create_md_parser(config, RendererHTML)
    return _parser


@dataclass(frozen=True)
class Use:
    """One reference on a page: its target as written and the page lines it covers (1-based).

    `form` is `cref`, `depends` (a block's body), `section` (a section tag) or `literalinclude`.
    """

    target: str
    form: str
    first: int
    last: int


@dataclass(frozen=True)
class InlineCode:
    """Inline code outside any reference, and its page line."""

    text: str
    line: int


@dataclass
class Page:
    """What scan_page found. `problems` are `(line, message)` pairs for malformed markup."""

    path: Path
    rel: str
    stamps: dict = field(default_factory=dict)
    stamps_line: int = 1
    uses: list = field(default_factory=list)
    inline_code: list = field(default_factory=list)
    problems: list = field(default_factory=list)


def split_title(text):
    """Splits `{cref}` content into `(title, target)`; title is None when there is none."""
    match = _TITLED_TARGET.match(text.strip())
    if match:
        return match["title"].strip(), match["target"].strip()
    return None, text.strip()


def scan_page(path, root):
    """Scans the page at `path` in the checkout at `root`."""
    path = Path(path).resolve()
    root = Path(root).resolve()
    text = path.read_text(encoding="utf-8")
    page = Page(path=path, rel=path.relative_to(root).as_posix())
    line_count = len(text.splitlines())
    tokens = _md().parse(text)
    _scan(tokens, 0, page, root, line_count, in_depends=False, top_level=True)
    return page


def _headings(tokens):
    """Returns `(index, line, level)` for each top-level heading; line is 0-based."""
    return [
        (i, token.map[0], int(token.tag[1:]))
        for i, token in enumerate(tokens)
        if token.type == "heading_open" and token.map
    ]


def _scan(tokens, offset, page, root, line_count, in_depends, top_level):
    headings = _headings(tokens) if top_level else []
    for i, token in enumerate(tokens):
        if token.type == "front_matter" and top_level:
            _read_stamps(token, page)
        elif token.type == "heading_open" and in_depends:
            page.problems.append(
                (offset + token.map[0] + 1,
                 "a heading inside a {depends} block renders as plain bold text; "
                 "tag the section with an empty {depends} under the heading instead")
            )
        elif token.type in ("fence", "colon_fence"):
            _scan_fence(tokens, i, token, offset, page, root, line_count, headings, in_depends)
        elif token.type == "inline" and token.map:
            _scan_inline(token, offset + token.map[0] + 1, page)


def _read_stamps(token, page):
    page.stamps_line = 2
    try:
        data = yaml.safe_load(token.content) or {}
    except yaml.YAMLError as error:
        page.problems.append((1, f"front matter is not valid YAML: {error}"))
        return
    stamps = data.get(STAMPS_KEY) if isinstance(data, dict) else None
    if stamps is None:
        return
    if not isinstance(stamps, dict) or not all(
        isinstance(key, str) and isinstance(value, str) for key, value in stamps.items()
    ):
        page.problems.append((1, f"{STAMPS_KEY} must map each target to its hash, as strings"))
        return
    page.stamps = dict(stamps)


def _scan_fence(tokens, i, token, offset, page, root, line_count, headings, in_depends):
    match = _DIRECTIVE_INFO.match(token.info.strip())
    if not match:
        return
    name, argument = match["name"], match["argument"].strip()
    first = offset + token.map[0] + 1
    last = offset + token.map[1]
    if name == "literalinclude":
        _scan_literalinclude(token, argument, first, last, page, root)
        return
    if name not in _MARKDOWN_BODY_DIRECTIVES:
        return
    if name == "depends":
        targets = argument.split()
        if not targets:
            page.problems.append((first, "{depends} names no target"))
        if token.content.strip():
            page.uses.extend(Use(target, "depends", first, last) for target in targets)
        else:
            section = _section_range(tokens, i, headings, offset, line_count)
            if section is None:
                page.problems.append(
                    (first, "an empty {depends} tags a section, so it must directly follow "
                            "the section's heading")
                )
            else:
                page.uses.extend(Use(target, "section", *section) for target in targets)
    nested = _md().parse(token.content)
    _scan(nested, offset + token.map[0] + 1, page, root, line_count,
          in_depends=in_depends or name == "depends", top_level=False)


def _section_range(tokens, i, headings, offset, line_count):
    """Returns the page lines of the section an empty {depends} at `tokens[i]` tags, or None.

    The tag must come right after its heading (heading_open, inline, heading_close). The section
    runs to the line before the next heading of the same or a higher level.
    """
    if i < 3 or tokens[i - 1].type != "heading_close" or tokens[i - 3].type != "heading_open":
        return None
    opening = tokens[i - 3]
    level = int(opening.tag[1:])
    start = opening.map[0]
    end = line_count
    for _index, line, other_level in headings:
        if line > start and other_level <= level:
            end = line
            break
    return offset + start + 1, offset + end


def _scan_literalinclude(token, argument, first, last, page, root):
    options = {}
    for line in token.content.splitlines():
        match = _OPTION.match(line.strip())
        if match:
            options[match["name"]] = match["value"].strip().strip('"').strip("'")
    start = _START_MARKER.match(options.get("start-after", ""))
    end = _END_MARKER.match(options.get("end-before", ""))
    if not start or not end or start["name"] != end["name"]:
        page.problems.append(
            (first, 'a literalinclude must show a marker region: :start-after: "[docs: name]" '
                    'and :end-before: "[/docs: name]"')
        )
        return
    source = (page.path.parent / argument).resolve()
    try:
        rel = source.relative_to(root).as_posix()
    except ValueError:
        page.problems.append((first, f"{argument} is outside the repository"))
        return
    page.uses.append(Use(f"{rel}#{start['name']}", "literalinclude", first, last))


def _scan_inline(token, line, page):
    for child in token.children or []:
        if child.type in ("softbreak", "hardbreak"):
            line += 1
        elif child.type == "myst_role" and child.meta.get("name") == "cref":
            _title, target = split_title(child.content)
            page.uses.append(Use(target, "cref", line, line))
        elif child.type == "code_inline":
            page.inline_code.append(InlineCode(child.content, line))
