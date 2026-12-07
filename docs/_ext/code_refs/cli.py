"""scripts/doc-refs.py: check pages' references, or stamp targets after reading them.

Run through uv from the repo root: `uv run scripts/doc-refs.py …`.

    doc-refs.py check            unresolved references, bare inline code and expired stamps
    doc-refs.py check --staged   the same, on the staged tree (the pre-commit hook runs this)
    doc-refs.py stamp PAGE TARGET
                                 show TARGET's code and its diff against HEAD, then, once
                                 confirmed, write its hash into PAGE's front matter
    doc-refs.py stamp --all [PAGE]
                                 list every missing or expired stamp (on PAGE, or on every
                                 design page), then, once confirmed, write them all

Stamping is the project owner's step: it records that the page was reviewed against the code.
"""

import argparse
import re
import subprocess
import sys
import tempfile
from pathlib import Path

import yaml

from .check import (Resolver, find_pages, hashed_targets, pending_stamps, resolve_problems,
                    stale_problems)
from .index import IndexBuildError, build_index
from .pages import STAMPS_KEY, scan_page
from .targets import TargetError

_REPO_ROOT = Path(__file__).resolve().parents[3]
_FRONT_MATTER = re.compile(r"\A---\n(?P<body>.*?\n)?---\n", re.DOTALL)


def main(argv=None):
    parser = argparse.ArgumentParser(prog="doc-refs.py", description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--root", type=Path, default=_REPO_ROOT,
                        help="the repository checkout (default: this one)")
    commands = parser.add_subparsers(dest="command", required=True)
    check = commands.add_parser("check", help="check every page")
    check.add_argument("--staged", action="store_true", help="check the staged tree")
    stamp = commands.add_parser("stamp", help="stamp one target on one page, or all with --all")
    stamp.add_argument("--all", action="store_true",
                       help="stamp every missing or expired stamp, on PAGE or on every page")
    stamp.add_argument("page", type=Path, nargs="?")
    stamp.add_argument("target", nargs="?")
    args = parser.parse_args(argv)
    if args.command == "stamp":
        if args.all and args.target is not None:
            stamp.error("--all takes no TARGET")
        if not args.all and args.target is None:
            stamp.error("give PAGE and TARGET, or --all")
    root = args.root.resolve()
    try:
        if args.command == "check":
            return run_check(root, staged=args.staged)
        if args.all:
            return run_stamp_all(root, args.page)
        return run_stamp(root, args.page, args.target)
    except IndexBuildError as error:
        print(f"doc-refs: {error}", file=sys.stderr)
        return 2


def run_check(root, staged=False):
    """Prints every problem in the checkout (or its staged tree); returns 1 if there is any."""
    with tempfile.TemporaryDirectory(prefix="doc-refs-") as temp:
        temp = Path(temp)
        if staged:
            tree = temp / "staged"
            subprocess.run(["git", "checkout-index", "-a", f"--prefix={tree.as_posix()}/"],
                           cwd=root, check=True)
        else:
            tree = root
        resolver = Resolver(tree, build_index(tree, temp / "index"))
        problems = []
        for page in find_pages(tree):
            problems.extend(resolve_problems(page, resolver))
            problems.extend(stale_problems(page, resolver))
    for problem in problems:
        print(problem)
    if problems:
        print(f"doc-refs: {len(problems)} problem(s)" + (" in the staged tree" if staged else ""))
    return 1 if problems else 0


def _page_path(root, page_arg):
    """Finds a page given relative to the working directory or to the repo root."""
    page_path = page_arg if page_arg.is_absolute() else Path.cwd() / page_arg
    return page_path if page_path.is_file() else root / page_arg


def run_stamp_all(root, page_arg=None, confirm=input):
    """Lists every missing or expired stamp, and writes them all once confirmed.

    Covers the one page given, or every design page. Unresolved references are left to `check`.
    """
    with tempfile.TemporaryDirectory(prefix="doc-refs-") as temp:
        resolver = Resolver(root, build_index(root, Path(temp) / "index"))
        if page_arg is None:
            pages = find_pages(root)
        else:
            page_path = _page_path(root, page_arg)
            if not page_path.is_file():
                print(f"doc-refs: no page at {page_arg}", file=sys.stderr)
                return 1
            pages = [scan_page(page_path, root)]
        pending = [(page, stamp) for page in pages for stamp in pending_stamps(page, resolver)]
    if not pending:
        print("Every stamp is up to date.")
        return 0
    for page, stamp in pending:
        print(f"{page.rel}: {stamp.key} {stamp.state} (lines {stamp.line_ranges}): "
              f"{stamp.stamp or '-'} -> {stamp.resolved.hash}")
    files = sorted({file for _, stamp in pending for file in stamp.resolved.files})
    diff = subprocess.run(["git", "diff", "--stat", "HEAD", "--", *files], cwd=root,
                          capture_output=True, text=True, encoding="utf-8", errors="replace")
    print("\n--- changes since HEAD ---")
    print(diff.stdout.rstrip() or "(none)" if diff.returncode == 0 else diff.stderr.strip())
    answer = confirm(f"\nStamp these {len(pending)} target(s)? [y/N] ")
    if answer.strip().lower() not in ("y", "yes"):
        print("Not stamped.")
        return 1
    for page, stamp in pending:
        write_stamp(page.path, stamp.key, stamp.resolved.hash)
    print(f"Stamped {len(pending)} target(s).")
    return 0


def run_stamp(root, page_arg, target, confirm=input):
    """Shows one target's code and diff, and stamps it on the page once confirmed."""
    page_path = _page_path(root, page_arg)
    with tempfile.TemporaryDirectory(prefix="doc-refs-") as temp:
        resolver = Resolver(root, build_index(root, Path(temp) / "index"))
        page = scan_page(page_path, root)
        try:
            resolved = resolver.resolve(target)
        except TargetError as error:
            print(f"doc-refs: {error}", file=sys.stderr)
            return 1
    if resolved.hash is None:
        print(f"doc-refs: {resolved.key} is a path; paths are never stamped", file=sys.stderr)
        return 1
    if resolved.key not in hashed_targets(page, resolver):
        print(f"doc-refs: no reference on {page.rel} uses {resolved.key}", file=sys.stderr)
        return 1
    print(resolved.text)
    diff = subprocess.run(["git", "diff", "HEAD", "--", *resolved.files], cwd=root,
                          capture_output=True, text=True, encoding="utf-8", errors="replace")
    print("\n--- changes since HEAD ---")
    print(diff.stdout.strip() or "(none)" if diff.returncode == 0 else diff.stderr.strip())
    if page.stamps.get(resolved.key) == resolved.hash:
        print(f"\n{resolved.key} is already stamped as {resolved.hash} on {page.rel}.")
        return 0
    answer = confirm(f"\nStamp {resolved.key} as {resolved.hash} on {page.rel}? [y/N] ")
    if answer.strip().lower() not in ("y", "yes"):
        print("Not stamped.")
        return 1
    write_stamp(page.path, resolved.key, resolved.hash)
    print("Stamped.")
    return 0


def write_stamp(path, key, value):
    """Sets `code-refs[key]` in the page's front matter, creating it if needed.

    Keeps the page's line endings, and leaves everything after the front matter unchanged.
    """
    raw = path.read_bytes().decode("utf-8")
    newline = "\r\n" if "\r\n" in raw else "\n"
    text = raw.replace("\r\n", "\n")
    match = _FRONT_MATTER.match(text)
    data = (yaml.safe_load(match["body"] or "") or {}) if match else {}
    rest = text[match.end():] if match else text
    data.setdefault(STAMPS_KEY, {})[key] = value
    dumped = yaml.safe_dump(data, sort_keys=True, allow_unicode=True,
                            default_flow_style=False, width=1000)
    text = f"---\n{dumped}---\n" + ("" if match else "\n") + rest
    path.write_bytes(text.replace("\n", newline).encode("utf-8"))
