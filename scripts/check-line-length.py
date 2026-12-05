"""Lists the lines over the column limit in the C++ sources. Warns only: always exits 0.

The format-check CMake target runs it before clang-format. clang-format keeps code within the
limit but never rewraps comments (ReflowComments: false in .clang-format), so this is what catches
a long comment line. The limit is ColumnLimit in the repo's .clang-format, and a column is a
character, not a byte.

Usage:
    python scripts/check-line-length.py <file-list>

<file-list> is a text file naming one source file per line, as format-check writes it
(<build>/format_files.txt). Each line over the limit is printed as

    path:line:col: warning: line is N columns, over the limit of LIMIT

with path relative to the repo root and col the first column past the limit.
"""

import re
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
DEFAULT_LIMIT = 100


def column_limit():
    """Reads ColumnLimit from the repo's .clang-format, falling back to the default."""
    try:
        text = (REPO_ROOT / ".clang-format").read_text(encoding="utf-8")
    except OSError:
        return DEFAULT_LIMIT
    match = re.search(r"^ColumnLimit:\s*(\d+)", text, re.MULTILINE)
    return int(match[1]) if match else DEFAULT_LIMIT


def display_path(path):
    try:
        return path.resolve().relative_to(REPO_ROOT).as_posix()
    except ValueError:
        return path.as_posix()


def long_lines(path, limit):
    """Yields (line number, length) for each line of path longer than limit characters."""
    with path.open(encoding="utf-8", errors="replace", newline="") as file:
        for number, line in enumerate(file, start=1):
            length = len(line.rstrip("\r\n"))
            if length > limit:
                yield number, length


def main(argv):
    if len(argv) != 2:
        print(__doc__, file=sys.stderr)
        return 0

    limit = column_limit()
    try:
        names = Path(argv[1]).read_text(encoding="utf-8").splitlines()
    except OSError as error:
        print(f"warning: can't read the file list {argv[1]}: {error}")
        return 0

    found = 0
    for name in filter(None, (n.strip() for n in names)):
        path = Path(name)
        try:
            for number, length in long_lines(path, limit):
                found += 1
                print(
                    f"{display_path(path)}:{number}:{limit + 1}: warning: "
                    f"line is {length} columns, over the limit of {limit}"
                )
        except OSError as error:
            print(f"{display_path(path)}: warning: can't read the file: {error}")

    if found:
        print(f"{found} line(s) over {limit} columns")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
