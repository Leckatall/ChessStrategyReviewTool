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

    # ViewModels
    viewmodels/repertoire_viewmodel.cpp
    viewmodels/repertoire_viewmodel.h
    viewmodels/repertoire_selection_viewmodel.cpp
    viewmodels/repertoire_selection_viewmodel.h
)

target_link_libraries(csrt_presentation
    PUBLIC
        Qt6::Core
        csrt_app
        # DEPRECATED: repertoire_selection_viewmodel.h uses concrete data-layer classes (RepertoirePersistence,
        # RepertoireService) instead of app-layer ports (ADR-0001 debt).
        # PUBLIC because that header includes data headers, which also lets UI see the data layer.
        csrt_data
)

target_include_directories(csrt_presentation PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
