# Doc-comment check over tests/: Doxygen with docs/Doxyfile.tests, failing on anything undocumented.
#
#   test-comments       runs the check
#
# Also registers the ctest test:
#   docs_test_comments  the same check
# The rules are in docs/conventions/documentation/comments.md. A missing Doxygen only skips the target and the
# test; configuring never fails because of it.

find_program(CSRT_DOXYGEN doxygen)

if(NOT CSRT_DOXYGEN)
    message(STATUS "test-comments: not defined, missing doxygen (https://www.doxygen.nl/)")
    return()
endif()

set(_csrt_test_comments_command
    "${CMAKE_COMMAND}" -E env "CSRT_TEST_COMMENTS_OUT=${CMAKE_BINARY_DIR}/test-comments-doxygen"
    "${CSRT_DOXYGEN}" Doxyfile.tests
)
add_custom_target(test-comments
    COMMAND ${_csrt_test_comments_command}
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}/docs"
    COMMENT "Doxygen: checking that everything in tests/ has a doc comment"
    VERBATIM
    USES_TERMINAL
)
add_test(NAME docs_test_comments
    COMMAND ${_csrt_test_comments_command}
    WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}/docs"
)
