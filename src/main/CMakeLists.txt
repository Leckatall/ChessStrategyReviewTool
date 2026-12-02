# Composition root (ADR-0002): builds the object graph. Linked by csrt and by tools in this repository.
add_library(csrt_root STATIC
    composition_root.cpp
    composition_root.h
)

target_link_libraries(csrt_root PUBLIC
    Qt6::Core
    Qt6::Widgets
    csrt_domain
    csrt_app
    csrt_data
    csrt_presentation
    csrt_ui
)

target_include_directories(csrt_root PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_executable(csrt main.cpp)
target_link_libraries(csrt PRIVATE csrt_root)
csrt_copy_env(csrt)
