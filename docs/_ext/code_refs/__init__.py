"""Doc-to-code references: pages name the code they rely on, and a check notices when it changes.

The convention is docs/conventions/documentation/code-references.md. Modules:

- normalise: the hash of a piece of C++ code, ignoring comments and whitespace.
- index: the symbol index, built by a Doxygen run over src/ and tests/.
- targets: resolves a reference target (marker region, symbol or path) to its hash.
- pages: finds a page's references, stamps and bare inline code.
- check: turns pages and targets into problems: unresolved references and expired stamps.
- sphinx_ext: the {cref} role, the {depends} directive and the build-time check.
- cli: scripts/doc-refs.py, which runs the check and stamps one target at a time.
"""
