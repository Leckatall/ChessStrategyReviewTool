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

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/src)

# Add subdirectories for modular libraries
add_subdirectory(src/domain)
add_subdirectory(src/app)
add_subdirectory(src/data)
add_subdirectory(src/presentation)
add_subdirectory(src/ui)

# Main executable
add_executable(csrt
    src/main.cpp
    src/app/app.cpp
    src/app/app.h
    src/utils/chess.h
    src/utils/env_loader.h
    resources.qrc
)

# Link libraries to main executable
target_link_libraries(csrt PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Network
    Qt6::Svg
    csrt_domain
    csrt_app
    csrt_data
    csrt_presentation
    csrt_ui
)

add_custom_command(
    TARGET csrt POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/.env
        $<TARGET_FILE_DIR:csrt>/.env
    COMMENT "Copying .env to build directory"
)

# Enable testing
enable_testing()
add_subdirectory(tests)
