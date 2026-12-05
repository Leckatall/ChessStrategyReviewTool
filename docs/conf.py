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

html_theme = "breeze"
html_title = "CSRT"

# Breeze: header tabs off, so the root toctree captions group the sidebar instead of each page
# becoming a tab. The secondary sidebar drops the GitHub stars badge, which calls the GitHub API
# from the reader's browser.
html_theme_options = {
    "header_tabs": False,
    "external_links": ["https://github.com/Leckatall/ChessStrategyReviewTool"],
    "sidebar_secondary": ["sidebar-toc.html", "edit-this-page.html"],
}

# Read by Breeze's "Edit this page" link.
html_context = {
    "github_user": "Leckatall",
    "github_repo": "ChessStrategyReviewTool",
    "github_version": "main",
    "doc_path": "docs",
}

# Breeze loads sphinxext.opengraph itself. Its share-preview images are off: the site isn't published.
ogp_social_cards = {"enable": False}
