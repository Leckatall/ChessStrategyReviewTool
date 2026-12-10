"""Checks the docs' references to code, or stamps one reference after review.

Run it through uv, which supplies MyST's parser, Pygments and PyYAML from the repo's uv project:
`uv run scripts/doc-refs.py --help`. `check` is the docs_refs test and the pre-commit hook;
`stamp` records a reviewed target, after the page lines relying on it were checked against the
code. The code is in docs/_ext/code_refs; the convention is docs/conventions/documentation/code-references.md.
"""

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "docs" / "_ext"))

from code_refs.cli import main  # noqa: E402

if __name__ == "__main__":
    sys.exit(main())
