"""Resolves a reference target to what it names and the hash a stamp must match.

A target is one of:

- a marker region, `path#name`: the lines between `// [docs: name]` and `// [/docs: name]`;
- a path, starting with a repository folder (`src/ui/board/`): it must exist, and has no hash;
- a symbol, any trailing part of a qualified name (`Session::addArrow`), through the index.
"""

from dataclasses import dataclass
from pathlib import Path, PurePosixPath

from .index import LookupFailure
from .normalise import region_hash

REPO_FOLDERS = ("src/", "tests/", "docs/", "cmake/", "scripts/")


class TargetError(ValueError):
    """A target that names nothing, or names something ambiguously."""


@dataclass(frozen=True)
class Resolved:
    """What a target names.

    `key` is the canonical form a stamp is stored under: `path#name` for a marker region, the
    fully qualified name for a symbol, the path for a path. `hash` is None for a path, which is
    never stamped. `files` are the repo-relative files the code lives in, and `text` is the code
    itself, as a reviewer reads it before stamping.
    """

    kind: str
    key: str
    hash: str | None
    files: tuple
    text: str


def is_path(text):
    """True if `text` reads as a repo-relative path: it starts with one of REPO_FOLDERS."""
    return text.startswith(REPO_FOLDERS)


def resolve(target, root, index):
    """Resolves `target` against the checkout at `root`. Raises TargetError if it can't.

    `index` may be None when the symbol index couldn't be built; symbol targets then fail.
    """
    target = target.strip()
    if not target:
        raise TargetError("empty reference target")
    if "#" in target:
        return _resolve_marker(target, Path(root))
    if is_path(target):
        return _resolve_path(target, Path(root))
    if index is None:
        raise TargetError(f"{target}: the symbol index is unavailable, so symbols can't resolve")
    return _resolve_symbol(target, Path(root), index)


def _repo_path(text):
    path = PurePosixPath(text)
    if path.is_absolute() or ".." in path.parts:
        raise TargetError(f"{text}: a path must be relative to the repository root, without ..")
    return path


def _resolve_path(target, root):
    path = _repo_path(target.rstrip("/") or target)
    if not (root / path).exists():
        raise TargetError(f"{target} does not exist")
    return Resolved("path", target, None, (path.as_posix(),), "")


def _resolve_marker(target, root):
    path_text, name = target.split("#", 1)
    path = _repo_path(path_text)
    file = root / path
    if not file.is_file():
        raise TargetError(f"{target}: {path_text} does not exist")
    lines = file.read_text(encoding="utf-8").splitlines()
    starts = [i for i, line in enumerate(lines) if line.strip() == f"// [docs: {name}]"]
    ends = [i for i, line in enumerate(lines) if line.strip() == f"// [/docs: {name}]"]
    if not starts or not ends:
        missing = "start" if not starts else "end"
        raise TargetError(f"{target}: no {missing} marker for the region {name} in {path_text}")
    if len(starts) > 1 or len(ends) > 1:
        raise TargetError(f"{target}: the region {name} is marked more than once in {path_text}")
    start, end = starts[0], ends[0]
    if end < start:
        raise TargetError(f"{target}: the end marker of {name} comes before its start marker")
    region = lines[start + 1 : end]
    shown = "\n".join(f"{start + 2 + i:>5}  {line}" for i, line in enumerate(region))
    key = f"{path.as_posix()}#{name}"
    return Resolved("marker", key, region_hash("\n".join(region)), (path.as_posix(),),
                    f"{path.as_posix()}:{start + 2}-{end}\n{shown}")


def _resolve_symbol(target, root, index):
    try:
        name, overloads = index.lookup(target)
    except LookupFailure as error:
        raise TargetError(str(error)) from error
    parts, shown, files = [], [], set()
    for entry in overloads:
        if entry.has_body:
            lines = (root / entry.body_file).read_text(encoding="utf-8").splitlines()
            body = lines[entry.body_start - 1 : entry.body_end]
            parts.append("\n".join(body))
            files.add(entry.body_file)
            shown.append(f"{entry.body_file}:{entry.body_start}-{entry.body_end}")
            shown.extend(f"{entry.body_start + i:>5}  {line}" for i, line in enumerate(body))
        else:
            parts.append(entry.signature)
            files.add(entry.file)
            shown.append(f"{entry.file}:{entry.line} (declaration only)")
            shown.append(f"       {entry.signature}")
    return Resolved("symbol", name, region_hash("\n".join(parts)), tuple(sorted(files)),
                    "\n".join(shown))
