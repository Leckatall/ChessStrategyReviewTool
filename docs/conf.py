"""Sphinx configuration for the CSRT documentation site. Build it with the docs CMake target."""

project = "ChessStrategyReviewTool"

extensions = [
    "myst_parser",
    "sphinxcontrib.mermaid",
]

# MyST: :::{note} admonitions, "Term / : definition" lists, GitHub-style anchors for headings
# down to ###, and plain ```mermaid fences rendered as diagrams, so pages read the same on GitHub.
myst_enable_extensions = ["colon_fence", "deflist"]
myst_heading_anchors = 3
myst_fence_as_directive = ["mermaid"]

exclude_patterns = ["_build"]

html_theme = "furo"
html_title = "CSRT"
