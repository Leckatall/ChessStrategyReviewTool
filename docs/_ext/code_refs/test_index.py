"""The test index: every Qt Test suite in tests/, read from the symbol index's Doxygen XML.

The symbol index (index.py) already runs Doxygen over tests/ with every member extracted, so the
doc comments of test cases, hooks, fields and helpers are in its XML. This module reads them, with
tests/CMakeLists.txt for the ctest names, into plain data that the {test-index} directive renders
(sphinx_ext.py). It has no Sphinx imports, so it can be unit-tested on its own.

A description is a list of paragraphs, each a list of `(kind, text)` runs, where kind is "text",
"code" or "strong". Doxygen links every name it recognises, even a plain word such as "FEN", so a
link becomes code only when it looks like code: a qualified name, a call, a file name or a
camel-case identifier. Qualified names, calls and `m_` fields in plain text become code too.
"""

import re
import xml.etree.ElementTree as ET
from dataclasses import dataclass, field
from pathlib import Path

LAYERS = (
    ("domain", "Domain"),
    ("app", "App"),
    ("data", "Data"),
    ("presentation", "Presentation"),
    ("ui", "UI"),
)
"""The folders under tests/ that hold suites, in layer order, with their headings."""

SUPPORT_FOLDER = "support"
HOOKS = ("initTestCase", "cleanupTestCase", "init", "cleanup")
TEST_NAMESPACE = "csrt::test"
CMAKE_LISTS = "tests/CMakeLists.txt"

_CREATE_TEST = re.compile(r"create_test\(\s*(?P<name>\w+)\s+SOURCES\s+(?P<source>[^\s)]+)")
_CODE_IN_TEXT = re.compile(
    r"(?<![\w:])((?:[A-Za-z_]\w*::)+~?[A-Za-z_]\w*(?:\(\))?|[A-Za-z_]\w*\(\)|m_\w+)"
)
_LOOKS_LIKE_CODE = re.compile(r"::|\(|\.\w|_|[a-z][A-Z]")


@dataclass(frozen=True)
class Row:
    """One documented item: a test case, hook, field, helper or support member."""

    name: str
    signature: str
    description: list
    file: str
    line: int


@dataclass
class Suite:
    """One test class and what the index shows about it."""

    name: str
    file: str
    line: int
    layer: str
    description: list
    ctest: str | None = None
    cases: list = field(default_factory=list)
    setup: list = field(default_factory=list)
    helpers: list = field(default_factory=list)
    uses: list = field(default_factory=list)

    @property
    def short_name(self):
        return self.name.rsplit("::", 1)[-1]


@dataclass
class SupportEntry:
    """One header in tests/support/ and its public members."""

    header: str
    title: str
    description: list
    line: int
    members: list = field(default_factory=list)
    used_by: list = field(default_factory=list)


@dataclass(frozen=True)
class Problem:
    """Something the index can't show properly: a missing comment or an unregistered test."""

    file: str
    line: int
    message: str


@dataclass
class TestIndex:
    """Everything the directive renders, plus the files it was built from."""

    suites: list
    support: list
    problems: list
    files: list

    def suites_in(self, layer):
        return [suite for suite in self.suites if suite.layer == layer]


def is_empty(description):
    return not any(text.strip() for paragraph in description for _, text in paragraph)


def build_test_index(xml_dir, repo_root):
    """Reads the symbol index's XML in `xml_dir` and `repo_root`/tests/CMakeLists.txt."""
    compounds = _read_compounds(Path(xml_dir))
    problems = []
    ctests = _read_ctests(Path(repo_root), problems)

    files = {}
    for compound in compounds:
        if compound.get("kind") == "file":
            path = _location_file(compound)
            if path and path.startswith("tests/"):
                files[path] = compound

    suites = []
    support = []
    for path in sorted(files):
        parts = path.split("/")
        folder = parts[1] if len(parts) > 2 else ""
        if folder == SUPPORT_FOLDER:
            if path.endswith(".h"):
                support.append(_support_entry(path, files[path], compounds, problems))
            continue
        if not path.endswith(".cpp"):
            continue
        if folder not in dict(LAYERS):
            problems.append(Problem(path, 1, f"{path} is not in a layer folder under tests/ "
                                    f"({', '.join(name for name, _ in LAYERS)})"))
            continue
        suite = _suite(path, folder, files[path], compounds, problems)
        if suite is None:
            continue
        suite.ctest = ctests.get(path)
        if suite.ctest is None:
            problems.append(Problem(path, suite.line, f"{path} has no create_test() in "
                                    f"{CMAKE_LISTS}, so ctest doesn't run it"))
        suites.append(suite)

    order = {name: position for position, (name, _) in enumerate(LAYERS)}
    suites.sort(key=lambda suite: (order[suite.layer], suite.file))
    by_header = {entry.header: entry for entry in support}
    for suite in suites:
        for header in suite.uses:
            if header in by_header:
                by_header[header].used_by.append(suite.short_name)
    for path in sorted(set(ctests) - set(files)):
        problems.append(Problem(CMAKE_LISTS, 1, f"create_test() names {path}, which doesn't exist"))

    read = sorted({*files, CMAKE_LISTS})
    return TestIndex(suites, support, problems, read)


# Reading the XML


def _read_compounds(xml_dir):
    """Returns every class, struct, namespace and file compounddef that index.xml lists."""
    compounds = []
    index_root = ET.parse(xml_dir / "index.xml").getroot()
    for compound in index_root.findall("compound"):
        if compound.get("kind") not in ("class", "struct", "union", "namespace", "file"):
            continue
        tree = ET.parse(xml_dir / f"{compound.get('refid')}.xml")
        compounds.extend(tree.getroot().iter("compounddef"))
    return compounds


def _read_ctests(repo_root, problems):
    """Maps each test source (repo-relative) to the ctest name create_test() gives it."""
    path = repo_root / CMAKE_LISTS
    try:
        text = path.read_text(encoding="utf-8")
    except OSError as error:
        problems.append(Problem(CMAKE_LISTS, 1, f"{CMAKE_LISTS} can't be read: {error}"))
        return {}
    return {f"tests/{match['source']}": match["name"] for match in _CREATE_TEST.finditer(text)}


def _location_file(element):
    location = element.find("location")
    return location.get("file") if location is not None else None


def _location_line(element):
    location = element.find("location")
    try:
        return int(location.get("line"))
    except (AttributeError, TypeError, ValueError):
        return 0


def _classes_in(compounds, path):
    """The classes and structs declared in `path`, one compound each, in source order.

    Doxygen sometimes writes a class twice, under its qualified name and under its bare name
    (from a use it couldn't resolve); the most qualified one is kept.
    """
    best = {}
    for compound in compounds:
        if compound.get("kind") not in ("class", "struct") or _location_file(compound) != path:
            continue
        key = _location_line(compound)
        name = compound.findtext("compoundname") or ""
        kept = best.get(key)
        if kept is None or name.count("::") > (kept.findtext("compoundname") or "").count("::"):
            best[key] = compound
    return [best[line] for line in sorted(best)]


def _members(compound):
    for section in compound.findall("sectiondef"):
        for member in section.findall("memberdef"):
            yield section.get("kind"), member


def _signature(member, prefix=""):
    """`type prefix+name args`; a variable leaves out its args, which repeat its initializer."""
    type_element = member.find("type")
    type_text = " ".join("".join(type_element.itertext()).split()) if type_element is not None else ""
    type_text = re.sub(r"\s+([*&]+)$", r"\1", _tidy_angles(type_text))
    name = prefix + (member.findtext("name") or "")
    args = ""
    if member.get("kind") in ("function", "slot", "signal"):
        args = _tidy_angles(member.findtext("argsstring") or "")
    return " ".join(part for part in (type_text, name + args) if part)


def _tidy_angles(text):
    """Doxygen writes `std::vector< QString >`; the sources write `std::vector<QString>`."""
    return re.sub(r"<\s+", "<", re.sub(r"\s+>", ">", text))


def _row(member, file, *, signature=None, problems, what):
    description = describe(member)
    line = _location_line(member)
    name = member.findtext("name") or ""
    if is_empty(description):
        problems.append(Problem(file, line, f"{what} {name} has no doc comment"))
    return Row(name, signature if signature is not None else _signature(member),
               description, file, line)


def _suite(path, layer, file_compound, compounds, problems):
    classes = _classes_in(compounds, path)
    test_classes = [
        compound for compound in classes
        if (compound.findtext("compoundname") or "").startswith(TEST_NAMESPACE + "::")
    ]
    if len(test_classes) != 1:
        problems.append(Problem(path, 1, f"{path} declares {len(test_classes)} test classes in "
                                f"{TEST_NAMESPACE}; the index expects one"))
        return None
    test_class = test_classes[0]
    name = test_class.findtext("compoundname")
    description = describe(test_class)
    line = _location_line(test_class)
    if is_empty(description):
        problems.append(Problem(path, line, f"test class {name} has no doc comment"))
    suite = Suite(name, path, line, layer, description)

    for section, member in sorted(_members(test_class), key=lambda item: _location_line(item[1])):
        member_name = member.findtext("name") or ""
        if section.endswith("slot"):
            if member_name in HOOKS:
                suite.setup.append(_row(member, path, signature=f"{member_name}()",
                                        problems=problems, what="hook"))
            else:
                suite.cases.append(_row(member, path, signature=member_name,
                                        problems=problems, what="test case"))
        elif member.get("kind") == "variable":
            suite.setup.append(_row(member, path, problems=problems, what="field"))
        else:
            suite.helpers.append(_row(member, path, problems=problems, what="helper"))
    hooks = [row for row in suite.setup if row.name in HOOKS]
    fields = [row for row in suite.setup if row.name not in HOOKS]
    suite.setup = hooks + fields

    helpers = list(suite.helpers)
    for compound in compounds:
        if compound.get("kind") != "namespace":
            continue
        for _, member in _members(compound):
            if _location_file(member) == path:
                helpers.append(_row(member, path, problems=problems, what="helper"))
    for compound in classes:
        if compound is test_class:
            continue
        class_name = (compound.findtext("compoundname") or "").rsplit("::", 1)[-1]
        description = describe(compound)
        class_line = _location_line(compound)
        if is_empty(description):
            problems.append(Problem(path, class_line, f"helper {class_name} has no doc comment"))
        helpers.append(Row(class_name, f"{compound.get('kind')} {class_name}", description,
                           path, class_line))
        for _, member in _members(compound):
            helpers.append(_row(member, path, signature=_signature(member, f"{class_name}::"),
                                problems=problems, what="helper"))
    suite.helpers = sorted(helpers, key=lambda row: row.line)

    suite.uses = [
        f"tests/{include.text}" for include in file_compound.findall("includes")
        if include.get("local") == "yes" and (include.text or "").startswith(SUPPORT_FOLDER + "/")
    ]
    return suite


def _support_entry(header, file_compound, compounds, problems):
    stem = header[: -len(".h")]
    sources = {header, stem + ".cpp"}
    classes = _classes_in(compounds, header)
    if len(classes) == 1:
        title = (classes[0].findtext("compoundname") or "").rsplit("::", 1)[-1]
        description = describe(classes[0])
        line = _location_line(classes[0])
    else:
        title = header.rsplit("/", 1)[-1]
        description = describe(file_compound)
        line = 1
    if is_empty(description):
        problems.append(Problem(header, line, f"{title} has no doc comment"))
    entry = SupportEntry(header, title, description, line)

    members = []
    for compound in classes:
        class_name = (compound.findtext("compoundname") or "").rsplit("::", 1)[-1]
        if len(classes) > 1:
            members.append(Row(class_name, f"{compound.get('kind')} {class_name}",
                               describe(compound), header, _location_line(compound)))
        for _, member in _members(compound):
            if member.get("prot") == "public":
                members.append(_row(member, header, problems=problems, what="member"))
    for compound in compounds:
        if compound.get("kind") != "namespace":
            continue
        for _, member in _members(compound):
            if _location_file(member) in sources:
                members.append(_row(member, header, problems=problems, what="function"))
    entry.members = sorted(members, key=lambda row: (row.file, row.line))
    return entry


# Descriptions


def describe(element):
    """Returns the brief and detailed description of `element` as paragraphs of runs."""
    paragraphs = []
    for tag in ("briefdescription", "detaileddescription"):
        description = element.find(tag)
        if description is None:
            continue
        for para in description.findall("para"):
            paragraphs.extend(_paragraphs(para))
    return [paragraph for paragraph in paragraphs if paragraph]


def _paragraphs(para):
    """A <para> gives one paragraph of runs, plus one per parameter or return value in it."""
    runs, extra = [], []
    _walk_children(para, runs, extra)
    return [_tidy(runs)] + [_tidy(paragraph) for paragraph in extra]


def _walk_children(element, runs, extra):
    if element.text:
        runs.append(("text", element.text))
    for child in element:
        _walk(child, runs, extra)
        if child.tail:
            runs.append(("text", child.tail))


def _walk(element, runs, extra):
    tag = element.tag
    if tag == "computeroutput":
        runs.append(("code", "".join(element.itertext())))
    elif tag == "ref":
        text = "".join(element.itertext())
        runs.append(("code" if _LOOKS_LIKE_CODE.search(text) else "text", text))
    elif tag == "parameterlist":
        for item in element.findall("parameteritem"):
            names = ", ".join(
                "".join(name.itertext()).strip()
                for name in item.iter("parametername")
            )
            paragraph = [("strong", f"{names}:"), ("text", " ")]
            for para in item.iter("para"):
                _walk_children(para, paragraph, extra)
            extra.append(paragraph)
    elif tag == "simplesect" and element.get("kind") == "return":
        paragraph = [("strong", "Returns:"), ("text", " ")]
        for para in element.findall("para"):
            _walk_children(para, paragraph, extra)
        extra.append(paragraph)
    elif tag == "bold":
        runs.append(("strong", "".join(element.itertext())))
    else:
        _walk_children(element, runs, extra)


def _tidy(runs):
    """Merges neighbouring runs of a kind, collapses whitespace and marks code in plain text."""
    merged = []
    for kind, text in runs:
        if merged and merged[-1][0] == kind and kind != "strong":
            merged[-1] = (kind, merged[-1][1] + text)
        else:
            merged.append((kind, text))
    tidy = []
    for kind, text in merged:
        text = re.sub(r"\s+", " ", text)
        if kind != "text":
            tidy.append((kind, text.strip()))
            continue
        for index, piece in enumerate(_CODE_IN_TEXT.split(text)):
            if piece:
                tidy.append(("code" if index % 2 else "text", piece))
    while tidy and tidy[0][0] == "text" and not tidy[0][1].strip():
        tidy.pop(0)
    while tidy and tidy[-1][0] == "text" and not tidy[-1][1].strip():
        tidy.pop()
    if tidy and tidy[0][0] == "text":
        tidy[0] = ("text", tidy[0][1].lstrip())
    if tidy and tidy[-1][0] == "text":
        tidy[-1] = ("text", tidy[-1][1].rstrip())
    return tidy
