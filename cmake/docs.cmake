# Documentation: the Sphinx site in docs/, built into <build>/docs-html.
#
#   docs        sphinx-build -W; fails on any warning (broken snippet marker, link, anchor or toctree entry)
#   docs-live   sphinx-autobuild: serves the site at http://127.0.0.1:8000 and rebuilds it, reloading the
#               browser, when a file in docs/, src/ or tests/ changes; runs until stopped with Ctrl+C
#
# Also registers the ctest test docs_build, which runs the same build.
# Sphinx comes from the repo's .venv, created from docs/requirements.txt:
#   uv venv .venv
#   uv pip install --python .venv -r docs/requirements.txt
# A missing sphinx-build only skips the target and the test; configuring never fails because of it.

# Only the repo's venv, so a system Sphinx with other extension versions is never picked up.
find_program(CSRT_SPHINX_BUILD sphinx-build
    HINTS "${PROJECT_SOURCE_DIR}/.venv/Scripts" "${PROJECT_SOURCE_DIR}/.venv/bin"
    NO_DEFAULT_PATH
)

if(NOT CSRT_SPHINX_BUILD)
    message(STATUS "docs: not defined, missing CSRT_SPHINX_BUILD (create .venv from docs/requirements.txt)")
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

find_program(CSRT_SPHINX_AUTOBUILD sphinx-autobuild
    HINTS "${PROJECT_SOURCE_DIR}/.venv/Scripts" "${PROJECT_SOURCE_DIR}/.venv/bin"
    NO_DEFAULT_PATH
)
if(NOT CSRT_SPHINX_AUTOBUILD)
    message(STATUS "docs-live: not defined, missing CSRT_SPHINX_AUTOBUILD (reinstall docs/requirements.txt)")
    return()
endif()

# A preview, not a check: warnings are shown but do not stop it. src/ and tests/ are watched for
# changes to the code inside [docs: ...] snippet regions.
add_custom_target(docs-live
    COMMAND "${CSRT_SPHINX_AUTOBUILD}" "${PROJECT_SOURCE_DIR}/docs" "${CMAKE_BINARY_DIR}/docs-live"
        --watch "${PROJECT_SOURCE_DIR}/src" --watch "${PROJECT_SOURCE_DIR}/tests" --open-browser
    COMMENT "Serving the documentation site with live reload (Ctrl+C to stop)"
    VERBATIM
    USES_TERMINAL
)
