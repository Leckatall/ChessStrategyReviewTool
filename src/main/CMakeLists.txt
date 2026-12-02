# Composition root (ADR-0002): builds the object graph. Linked by csrt and by tools in this repository.
add_library(csrt_root STATIC
    composition_root.cpp
    composition_root.h
)

# Main depends on data and ui only (ADR-0001). PUBLIC because composition_root.h names types from every layer.
target_link_libraries(csrt_root PUBLIC
    csrt_data
    csrt_ui
)

target_include_directories(csrt_root PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_executable(csrt main.cpp)
target_link_libraries(csrt PRIVATE
    csrt_root
    Qt6::Widgets  # main.cpp creates the QApplication
)
csrt_copy_env(csrt)
