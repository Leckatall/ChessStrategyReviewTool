cmake_minimum_required(VERSION 3.21)
project(ChessStrategyReviewTool VERSION 0.0.1)

set(CSRT_VERSION_SUFFIX "-alpha")
set(CSRT_VERSION "${PROJECT_VERSION}${CSRT_VERSION_SUFFIX}")
# C++ Standard Configuration
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Qt Configuration
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt6
find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    Network
    Svg
    SvgWidgets
    Test  # Add for testing
)

# Disservin/chess-library is header-only and publishes no release tags, so this tracks the tip of master.
include(FetchContent)
FetchContent_Declare(chess_library
    GIT_REPOSITORY https://github.com/Disservin/chess-library.git
    GIT_TAG master
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(chess_library)
add_library(chess_library INTERFACE)
target_include_directories(chess_library SYSTEM INTERFACE ${chess_library_SOURCE_DIR}/include)

# Copies .env next to an executable; LichessExplorerService reads its token from there.
function(csrt_copy_env target)
    add_custom_command(
        TARGET ${target} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${CMAKE_SOURCE_DIR}/.env
            $<TARGET_FILE_DIR:${target}>/.env
        COMMENT "Copying .env to ${target}'s build directory"
    )
endfunction()

# Add subdirectories for modular libraries
add_subdirectory(src/domain)
add_subdirectory(src/legacy)
add_subdirectory(src/app)
add_subdirectory(src/data)
add_subdirectory(src/presentation)
add_subdirectory(src/ui)

# Composition root library and the csrt executable
add_subdirectory(src/main)

# Enable testing
enable_testing()
add_subdirectory(tests)

# Code style check targets: lint, lint-fix, format-check, format
include(cmake/lint.cmake)

# Documentation site: docs target and docs_build test
include(cmake/docs.cmake)

# Doc-comment check over tests/: test-comments target and docs_test_comments test
include(cmake/test-comments.cmake)
