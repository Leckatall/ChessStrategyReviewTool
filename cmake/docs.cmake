# Documentation: the Sphinx site in docs/, built into <build>/docs-html.
#
#   docs        sphinx-build -W; fails on any warning (broken snippet marker, link, anchor or toctree
#               entry, or a reference to code that doesn't resolve)
#
# Also registers ctest tests:
#   docs_build          the same build as the docs target
#   docs_refs           scripts/doc-refs.py check: also fails on a missing or expired stamp
#                       (docs/conventions/code-references.md)
#   docs_refs_selftest  the unit tests of docs/_ext/code_refs
# Sphinx comes from the repo's .venv, created from docs/requirements.txt:
#   uv venv .venv
#   uv pip install --python .venv -r docs/requirements.txt
# A missing sphinx-build only skips the target and the tests; configuring never fails because of it.

# Only the repo's venv, so a system Sphinx with other extension versions is never picked up.
find_program(CSRT_SPHINX_BUILD sphinx-build
    HINTS "${PROJECT_SOURCE_DIR}/.venv/Scripts" "${PROJECT_SOURCE_DIR}/.venv/bin"
    NO_DEFAULT_PATH
)
find_program(CSRT_DOCS_PYTHON NAMES python python3
    HINTS "${PROJECT_SOURCE_DIR}/.venv/Scripts" "${PROJECT_SOURCE_DIR}/.venv/bin"
    NO_DEFAULT_PATH
)

if(NOT CSRT_SPHINX_BUILD OR NOT CSRT_DOCS_PYTHON)
    message(STATUS "docs: not defined, missing the docs venv (create .venv from docs/requirements.txt)")
    return()
endif()

set(_csrt_sphinx_args -W --keep-going -q -b html "${PROJECT_SOURCE_DIR}/docs" "${CMAKE_BINARY_DIR}/docs-html")
add_custom_target(docs
    COMMAND "${CSRT_SPHINX_BUILD}" ${_csrt_sphinx_args}
    COMMENT "Building the documentation site"
    VERBATIM
    USES_TERMINAL
)
add_test(NAME docs_build COMMAND "${CSRT_SPHINX_BUILD}" ${_csrt_sphinx_args})

add_test(NAME docs_refs
    COMMAND "${CSRT_DOCS_PYTHON}" "${PROJECT_SOURCE_DIR}/scripts/doc-refs.py" check
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
)
add_test(NAME docs_refs_selftest
    COMMAND "${CSRT_DOCS_PYTHON}" -m unittest discover
        -s "${PROJECT_SOURCE_DIR}/docs/_ext/code_refs/tests" -t "${PROJECT_SOURCE_DIR}/docs/_ext"
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
)
