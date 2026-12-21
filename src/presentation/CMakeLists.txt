# Presentation Layer Library
add_library(csrt_presentation STATIC
    # Utils
    utils.h

    # Board
    board/board_vm.cpp
    board/board_vm.h

    # Explorer
    explorer/explorer_table_model.cpp
    explorer/explorer_table_model.h
    explorer/explorer_vm.cpp
    explorer/explorer_vm.h

    # Repertoire
    repertoire/repertoire_file_vm.cpp
    repertoire/repertoire_file_vm.h
)

target_link_libraries(csrt_presentation
    PUBLIC
        Qt6::Core
        csrt_app
)

target_include_directories(csrt_presentation PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
