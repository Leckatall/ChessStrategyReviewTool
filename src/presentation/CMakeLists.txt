# Presentation Layer Library
add_library(csrt_presentation STATIC
    # Utils
    utils.h

    # Models
    models/chessboard/board_tblmodel.h
    models/chessboard/board_tblmodel.cpp
    models/chessboard/board_proxytblmodel.cpp
    models/chessboard/board_proxytblmodel.h
    models/explorer_tblmodel.cpp
    models/explorer_tblmodel.h

    # ViewModels
    viewmodels/explorer_viewmodel.cpp
    viewmodels/explorer_viewmodel.h
    viewmodels/repertoire_viewmodel.cpp
    viewmodels/repertoire_viewmodel.h
    viewmodels/board_table_viewmodel.cpp
    viewmodels/board_table_viewmodel.h
    viewmodels/repertoire_selection_viewmodel.cpp
    viewmodels/repertoire_selection_viewmodel.h
)

target_link_libraries(csrt_presentation PUBLIC
    Qt6::Core
    Qt6::Widgets
    csrt_domain
    csrt_app
    csrt_data
)

target_include_directories(csrt_presentation PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
