"""Page types: every page declares its type, and a status where its type has statuses.

The convention is docs/conventions/documentation/documentation-conventions.md. Modules:

- types: the page types, their homes, statuses and status notes; the single source of truth.
- check: a page's front-matter problems: a missing or unknown type, a wrong status or
  superseded-by, a page outside its type's home.
- sphinx_ext: the build-time check, the status note after each page's title, and the {planned}
  and {page-type-table} directives.
"""
