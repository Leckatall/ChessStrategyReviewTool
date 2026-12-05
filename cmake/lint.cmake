# Code style checks: clang-tidy (naming, function complexity) and clang-format (formatting).
# The rules live in .clang-tidy and .clang-format at the repo root; see docs/conventions/coding-style.md.
#
#   lint          clang-tidy over every src/ and tests/ translation unit; fails on any warning
#   lint-fix      the same, applying clang-tidy's fixes
#   format-check  clang-format dry run over src/ and tests/; fails if any file would change.
#                 First lists every line over the column limit, comments included, without failing
#                 (scripts/check-line-length.py; needs Python)
#   format        clang-format in place over src/ and tests/
#
# A missing tool only skips the targets that need it; configuring never fails because of one.

# Prefer the standalone LLVM install over the copies CLion puts on PATH.
set(_csrt_llvm_hints "$ENV{ProgramFiles}/LLVM/bin")
find_program(CSRT_CLANG_TIDY clang-tidy HINTS ${_csrt_llvm_hints})
find_program(CSRT_CLANG_FORMAT clang-format HINTS ${_csrt_llvm_hints})
find_program(CSRT_CLANG_APPLY_REPLACEMENTS clang-apply-replacements HINTS ${_csrt_llvm_hints})
find_program(CSRT_RUN_CLANG_TIDY NAMES run-clang-tidy run-clang-tidy.py HINTS ${_csrt_llvm_hints})
find_package(Python3 COMPONENTS Interpreter QUIET)

# clang-tidy: run-clang-tidy matches this regex (Python re) against compile-database paths.
# It takes src/ and tests/ sources and skips generated ones under the build folder.
set(_csrt_tidy_files "^(?!.*[/\\\\]build[/\\\\]).*[/\\\\](src|tests)[/\\\\]")
set(_csrt_tidy_extra_args)
if(MINGW)
    # The same target .clangd adds; without it clang-tidy parses with the wrong standard library.
    list(APPEND _csrt_tidy_extra_args -extra-arg=--target=x86_64-w64-mingw32)
endif()

set(_csrt_tidy_missing)
foreach(_tool CSRT_CLANG_TIDY CSRT_CLANG_APPLY_REPLACEMENTS CSRT_RUN_CLANG_TIDY)
    if(NOT ${_tool})
        list(APPEND _csrt_tidy_missing ${_tool})
    endif()
endforeach()
if(NOT Python3_Interpreter_FOUND)
    list(APPEND _csrt_tidy_missing Python3)
endif()

if(_csrt_tidy_missing)
    message(STATUS "lint, lint-fix: not defined, missing ${_csrt_tidy_missing}")
else()
    set(_csrt_tidy_command
        ${Python3_EXECUTABLE} ${CSRT_RUN_CLANG_TIDY}
        -p ${CMAKE_BINARY_DIR}
        -clang-tidy-binary ${CSRT_CLANG_TIDY}
        -quiet
        ${_csrt_tidy_extra_args}
    )
    add_custom_target(lint
        COMMAND ${_csrt_tidy_command} -warnings-as-errors=* ${_csrt_tidy_files}
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        USES_TERMINAL
        COMMENT "clang-tidy: checking naming and function complexity"
        VERBATIM
    )
    add_custom_target(lint-fix
        COMMAND ${_csrt_tidy_command}
            -fix -clang-apply-replacements-binary ${CSRT_CLANG_APPLY_REPLACEMENTS}
            ${_csrt_tidy_files}
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        USES_TERMINAL
        COMMENT "clang-tidy: applying fixes"
        VERBATIM
    )
endif()

# clang-format: the file list goes in a file, which keeps the command line short.
if(NOT CSRT_CLANG_FORMAT)
    message(STATUS "format-check, format: not defined, missing CSRT_CLANG_FORMAT")
else()
    file(GLOB_RECURSE _csrt_format_files CONFIGURE_DEPENDS
        ${CMAKE_SOURCE_DIR}/src/*.h
        ${CMAKE_SOURCE_DIR}/src/*.cpp
        ${CMAKE_SOURCE_DIR}/tests/*.h
        ${CMAKE_SOURCE_DIR}/tests/*.cpp
    )
    list(JOIN _csrt_format_files "\n" _csrt_format_list)
    set(_csrt_format_list_file ${CMAKE_BINARY_DIR}/format_files.txt)
    file(WRITE ${_csrt_format_list_file} "${_csrt_format_list}\n")

    # Line length: clang-format never rewraps comments, so a script lists long lines first. It
    # only warns, so it runs before clang-format and its list appears even when formatting fails.
    set(_csrt_line_length_command)
    if(Python3_Interpreter_FOUND)
        set(_csrt_line_length_command
            COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/scripts/check-line-length.py
                ${_csrt_format_list_file}
        )
    else()
        message(STATUS "format-check: line-length warnings off, missing Python3")
    endif()

    add_custom_target(format-check
        ${_csrt_line_length_command}
        COMMAND ${CSRT_CLANG_FORMAT} --dry-run --Werror --files=${_csrt_format_list_file}
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        USES_TERMINAL
        COMMENT "clang-format: checking formatting"
        VERBATIM
    )
    add_custom_target(format
        COMMAND ${CSRT_CLANG_FORMAT} -i --files=${_csrt_format_list_file}
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        USES_TERMINAL
        COMMENT "clang-format: formatting src/ and tests/"
        VERBATIM
    )
endif()
