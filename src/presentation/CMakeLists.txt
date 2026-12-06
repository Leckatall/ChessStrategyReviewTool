# Presentation Layer Library
add_library(csrt_presentation STATIC
    # Utils
    utils.h

    # Models
    models/explorer_tblmodel.cpp
    models/explorer_tblmodel.h

    # ViewModels
    viewmodels/explorer_viewmodel.cpp
    viewmodels/explorer_viewmodel.h
    viewmodels/repertoire_viewmodel.cpp
    viewmodels/repertoire_viewmodel.h
    viewmodels/board_viewmodel.cpp
    viewmodels/board_viewmodel.h
    viewmodels/repertoire_selection_viewmodel.cpp
    viewmodels/repertoire_selection_viewmodel.h
)

target_link_libraries(csrt_presentation
    PUBLIC
        Qt6::Core
        csrt_app
        # DEPRECATED: view models and explorer_tblmodel.h use concrete data-layer classes instead of app-layer ports (ADR-0001 debt).
        # PUBLIC because those headers include data headers, which also lets UI see the data layer.
        csrt_data
)

target_include_directories(csrt_presentation PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
