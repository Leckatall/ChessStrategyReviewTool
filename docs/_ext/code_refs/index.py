"""The symbol index: every class, function, variable and enum in src/ and tests/, from Doxygen.

The index is a Doxygen run with docs/Doxyfile.index, separate from the API reference's run, so it
covers every layer whether or not its doc comments are written.
"""

import re
import shutil
import subprocess
import xml.etree.ElementTree as ET
from dataclasses import dataclass
from pathlib import Path


class IndexBuildError(RuntimeError):
    """Doxygen could not be run, or failed."""


class LookupFailure(LookupError):
    """A name matches no symbol, or more than one."""


@dataclass(frozen=True)
class Entry:
    """One declaration of a symbol. Overloads are separate entries under the same name.

    Paths are relative to the indexed root, with forward slashes. `body_*` is None when Doxygen
    records no body (a signal, a pure virtual, a variable); `signature` stands in for it then.
    """

    name: str
    kind: str
    file: str
    line: int
    body_file: str | None
    body_start: int | None
    body_end: int | None
    signature: str

    @property
    def has_body(self):
        return self.body_file is not None


def split_name(name):
    """Splits a qualified name on `::`, except inside template arguments."""
    parts, depth, current = [], 0, ""
    index = 0
    while index < len(name):
        char = name[index]
        if char == "<":
            depth += 1
        elif char == ">":
            depth -= 1
        if depth == 0 and name.startswith("::", index):
            parts.append(current.strip())
            current = ""
            index += 2
            continue
        current += char
        index += 1
    parts.append(current.strip())
    return [part for part in parts if part]


_CALL_ARGUMENTS = re.compile(r"\(.*\)$")


def strip_call(text):
    """Returns `text` without a trailing argument list: `squareOrigin(square)` → `squareOrigin`."""
    return _CALL_ARGUMENTS.sub("", text.strip())


class SymbolIndex:
    """Symbols by qualified name, found by any trailing part of it (`Session::addArrow`)."""

    def __init__(self, entries):
        self._by_name = {}
        for entry in _fold_duplicates(entries):
            self._by_name.setdefault(entry.name, []).append(entry)
        for overloads in self._by_name.values():
            overloads.sort(key=lambda entry: (entry.file, entry.line))
        self._by_last = {}
        for name in self._by_name:
            parts = split_name(name)
            if parts:
                self._by_last.setdefault(parts[-1], set()).add(name)

    @classmethod
    def from_xml(cls, xml_dir):
        """Reads the compounds that Doxygen's index.xml lists, ignoring stale files beside it."""
        xml_dir = Path(xml_dir)
        entries = []
        index_root = ET.parse(xml_dir / "index.xml").getroot()
        for compound in index_root.findall("compound"):
            if compound.get("kind") not in ("class", "struct", "union", "namespace", "file"):
                continue
            tree = ET.parse(xml_dir / f"{compound.get('refid')}.xml")
            for compound_def in tree.getroot().iter("compounddef"):
                entries.extend(_compound_entries(compound_def))
        return cls(entries)

    def candidates(self, text):
        """Returns the qualified names that `text` (args stripped) is a trailing part of.

        A bare class name means the class, not its constructor: a constructor (`X::X`) matches
        only when `text` names it with both parts.
        """
        parts = split_name(strip_call(text))
        if not parts:
            return []
        names = []
        for name in self._by_last.get(parts[-1], ()):
            name_parts = split_name(name)
            if name_parts[-len(parts) :] != parts:
                continue
            is_constructor = len(name_parts) > 1 and name_parts[-1] == name_parts[-2]
            if is_constructor and len(parts) < 2:
                continue
            names.append(name)
        return sorted(names)

    def lookup(self, text):
        """Returns `(qualified name, overloads)` for the one symbol that `text` names.

        Raises LookupFailure when no symbol or more than one matches.
        """
        names = self.candidates(text)
        if not names:
            raise LookupFailure(f"no symbol in src/ or tests/ is named {strip_call(text)}")
        if len(names) > 1:
            raise LookupFailure(
                f"{strip_call(text)} is ambiguous: it names {', '.join(names)}; "
                "qualify it further"
            )
        return names[0], list(self._by_name[names[0]])


def build_index(root, out_dir):
    """Runs Doxygen over `root`/src and `root`/tests into `out_dir` and returns the index.

    `root` is a repository checkout (or a staged export of one); its docs/Doxyfile.index gives
    the settings. Raises IndexBuildError if Doxygen is missing or fails.
    """
    root = Path(root).resolve()
    out_dir = Path(out_dir).resolve()
    doxygen = shutil.which("doxygen")
    if doxygen is None:
        raise IndexBuildError("Doxygen not found on PATH: symbol references can't be resolved")
    try:
        doxyfile = (root / "docs" / "Doxyfile.index").read_text(encoding="utf-8")
    except OSError as error:
        raise IndexBuildError(f"docs/Doxyfile.index can't be read in {root}: {error}") from error
    root_path = root.as_posix()
    doxyfile += (
        f'\nINPUT = "{root_path}/src" "{root_path}/tests"\n'
        f'EXCLUDE = "{root_path}/src/legacy"\n'
        f'STRIP_FROM_PATH = "{root_path}"\n'
        f'OUTPUT_DIRECTORY = "{out_dir.as_posix()}"\n'
    )
    out_dir.mkdir(parents=True, exist_ok=True)
    try:
        result = subprocess.run(
            [doxygen, "-"],
            cwd=root,
            input=doxyfile,
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="replace",
            check=False,
        )
    except OSError as error:
        raise IndexBuildError(f"Doxygen could not be run: {error}") from error
    if result.returncode != 0:
        raise IndexBuildError(
            f"Doxygen exited with code {result.returncode}: {result.stderr.strip()[-500:]}"
        )
    return SymbolIndex.from_xml(out_dir / "xml")


def _int(value):
    try:
        return int(value)
    except (TypeError, ValueError):
        return None


def _location(element):
    """Returns `(file, line, body_file, body_start, body_end)` from a <location> element."""
    location = element.find("location")
    if location is None:
        return None
    body_file = location.get("bodyfile")
    body_start = _int(location.get("bodystart"))
    body_end = _int(location.get("bodyend"))
    if not body_file or body_start is None or body_end is None or body_end < body_start:
        body_file, body_start, body_end = None, None, None
    return location.get("file"), _int(location.get("line")) or 0, body_file, body_start, body_end


def _compound_entries(compound_def):
    kind = compound_def.get("kind")
    compound_name = compound_def.findtext("compoundname") or ""
    entries = []
    if kind in ("class", "struct", "union"):
        location = _location(compound_def)
        if location:
            entries.append(Entry(compound_name, kind, *location, signature=f"{kind} {compound_name}"))
    for member_def in compound_def.iter("memberdef"):
        location = _location(member_def)
        if location is None:
            continue
        name = member_def.findtext("qualifiedname")
        if not name:
            member = member_def.findtext("name") or ""
            name = member if kind == "file" else f"{compound_name}::{member}"
        signature = " ".join(
            text
            for text in (
                member_def.findtext("definition"),
                member_def.findtext("argsstring"),
                member_def.findtext("initializer"),
            )
            if text
        )
        member_kind = member_def.get("kind")
        entries.append(Entry(name, member_kind, *location, signature=signature))
        if member_kind == "enum":
            # An enum value has no location of its own: it stands for its enum.
            for value in member_def.findall("enumvalue"):
                value_name = f"{name}::{value.findtext('name')}"
                entries.append(Entry(value_name, "enumvalue", *location, signature=signature))
    return entries


def _fold_duplicates(entries):
    """Keeps one entry per declaration, under its most qualified name.

    Doxygen lists a member of `namespace csrt::ui { class X … }` both as `csrt::ui::X::m` and,
    from the out-of-line definitions, as `X::m`; a free function appears under its namespace and
    its file. Entries for the same kind, place and last name component are one declaration.

    A using-declaration (`using csrt::domain::ArrowKind;` in a test) appears as a member of its
    file named `ArrowKind`, at the place of the `using`. An entry whose whole name is the tail of
    a more qualified entry of the same kind is such a copy, and is dropped.
    """
    best = {}
    for entry in entries:
        parts = split_name(entry.name)
        key = (entry.kind, entry.file, entry.line, parts[-1] if parts else entry.name)
        kept = best.get(key)
        if kept is None or len(parts) > len(split_name(kept.name)):
            best[key] = entry
    folded = list(best.values())
    names_by_last = {}
    for entry in folded:
        parts = split_name(entry.name)
        if parts:
            names_by_last.setdefault((entry.kind, parts[-1]), set()).add(tuple(parts))
    return [entry for entry in folded if not _is_copy(entry, names_by_last)]


def _is_copy(entry, names_by_last):
    parts = tuple(split_name(entry.name))
    if not parts:
        return False
    return any(
        len(other) > len(parts) and other[-len(parts) :] == parts
        for other in names_by_last.get((entry.kind, parts[-1]), ())
    )
