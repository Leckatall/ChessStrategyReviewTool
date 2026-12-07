"""Checks the docs' references to code, or stamps one reference after review.

Run it with the docs venv's Python (`.venv/Scripts/python.exe scripts/doc-refs.py --help`), which
has Sphinx's MyST parser and Pygments. `check` is the docs_refs test and the pre-commit hook;
`stamp` is the project owner's step. The code is in docs/_ext/code_refs; the convention is
docs/conventions/code-references.md.
"""

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "docs" / "_ext"))

from code_refs.cli import main  # noqa: E402

if __name__ == "__main__":
    sys.exit(main())
