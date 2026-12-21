# Documentation: the Sphinx site in docs/, built into <build>/docs-html.
#
#   docs        sphinx-build -W; fails on any warning (broken snippet marker, link, anchor or toctree
#               entry, a reference to code that doesn't resolve, or an error in a {diagram} block)
#
# Also registers ctest tests:
#   docs_build          the same build as the docs target
#   docs_refs           scripts/doc-refs.py check: also fails on a missing or expired stamp
#                       (docs/conventions/documentation/code-references.md)
#   docs_refs_selftest  the unit tests of docs/_ext/code_refs
#   docs_page_types_selftest
#                       the unit tests of docs/_ext/page_types, which checks each page's type
#                       and status (docs/conventions/documentation/documentation-conventions.md)
#   docs_diagrams_selftest
#                       docs/_ext/diagram_tests: a small Sphinx build with the site's diagram
#                       settings that checks the Lato faces in docs/fonts reach the built site
#                       and the figures follow the theme's light and dark attribute
# The Python tools come from the uv project at the repo root (pyproject.toml, uv.lock). Each command
# goes through `uv run --locked`, which creates or updates .venv to match the lockfile first and
# fails if the lockfile is out of date with pyproject.toml.
# A missing uv only skips the target and the tests; configuring never fails because of it.

find_program(CSRT_UV uv)

if(NOT CSRT_UV)
    message(STATUS "docs: not defined, missing uv (https://docs.astral.sh/uv/)")
    return()
endif()

set(_csrt_uv_run "${CSRT_UV}" run --project "${PROJECT_SOURCE_DIR}" --locked)
set(_csrt_sphinx_args -W --keep-going -q -b html "${PROJECT_SOURCE_DIR}/docs" "${CMAKE_BINARY_DIR}/docs-html")
add_custom_target(docs
    COMMAND ${_csrt_uv_run} sphinx-build ${_csrt_sphinx_args}
    COMMENT "Building the documentation site"
    VERBATIM
    USES_TERMINAL
)
add_test(NAME docs_build COMMAND ${_csrt_uv_run} sphinx-build ${_csrt_sphinx_args})

add_test(NAME docs_refs
    COMMAND ${_csrt_uv_run} python "${PROJECT_SOURCE_DIR}/scripts/doc-refs.py" check
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
)
add_test(NAME docs_refs_selftest
    COMMAND ${_csrt_uv_run} python -m unittest discover
        -s "${PROJECT_SOURCE_DIR}/docs/_ext/code_refs/tests" -t "${PROJECT_SOURCE_DIR}/docs/_ext"
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
)
add_test(NAME docs_page_types_selftest
    COMMAND ${_csrt_uv_run} python -m unittest discover
        -s "${PROJECT_SOURCE_DIR}/docs/_ext/page_types/tests" -t "${PROJECT_SOURCE_DIR}/docs/_ext"
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
)
add_test(NAME docs_diagrams_selftest
    COMMAND ${_csrt_uv_run} python -m unittest discover
        -s "${PROJECT_SOURCE_DIR}/docs/_ext/diagram_tests" -t "${PROJECT_SOURCE_DIR}/docs/_ext"
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
)
