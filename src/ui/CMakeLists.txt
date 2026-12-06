# UI Layer Library
# New code goes in a folder per feature (board/) or in common/.
set(BOARD
        board/board_component.cpp
        board/board_component.h
        board/board_graphics_view.cpp
        board/board_graphics_view.h
        board/board_style.h)
set(COMMON
        common/layouts/square_layout.cpp
        common/layouts/square_layout.h)

# DEPRECATED: components/ and compound_widgets/ take no new code; see docs/conventions/composing-widgets.md.
set(EXPLORER_COMPONENTS
        components/explorer/explorer_tblview.cpp
        components/explorer/explorer_tblview.h
        components/explorer/winrate_delegate.cpp
        components/explorer/winrate_delegate.h
)
set(OTHER_COMPONENTS
        components/createrepomodal.cpp
        components/createrepomodal.h
        components/repertoire/move_card.cpp
        components/repertoire/move_card.h
        components/repertoire/moves_deck.cpp
        components/repertoire/moves_deck.h
)
set(COMMON_COMPONENTS
        components/common/stats_painter.cpp
        components/common/stats_painter.h)

set(COMPONENTS
        ${EXPLORER_COMPONENTS}
        ${OTHER_COMPONENTS}
        ${COMMON_COMPONENTS})
set(WIDGETS
        compound_widgets/explorer_table.cpp
        compound_widgets/explorer_table.h
        compound_widgets/repertoire_manager_widget.cpp
        compound_widgets/repertoire_manager_widget.h
        compound_widgets/repertoire_selection_widget.cpp
        compound_widgets/repertoire_selection_widget.h)
set(MAIN_WINDOW
        mainwindow/main_window.cpp
        mainwindow/main_window.h
        mainwindow/menu_bar.h)

add_library(csrt_ui STATIC
        ${BOARD}
        ${COMMON}
        ${COMPONENTS}
        ${WIDGETS}
        ${MAIN_WINDOW})

# Chess piece images, served at :/chess/<piece>.svg
qt_add_resources(csrt_ui "csrt_chess_pieces"
        PREFIX "/chess"
        BASE "${PROJECT_SOURCE_DIR}/resources/chess"
        FILES
            ${PROJECT_SOURCE_DIR}/resources/chess/b_bishop.svg
            ${PROJECT_SOURCE_DIR}/resources/chess/b_king.svg
            ${PROJECT_SOURCE_DIR}/resources/chess/b_knight.svg
            ${PROJECT_SOURCE_DIR}/resources/chess/b_pawn.svg
            ${PROJECT_SOURCE_DIR}/resources/chess/b_queen.svg
            ${PROJECT_SOURCE_DIR}/resources/chess/b_rook.svg
            ${PROJECT_SOURCE_DIR}/resources/chess/w_bishop.svg
            ${PROJECT_SOURCE_DIR}/resources/chess/w_king.svg
            ${PROJECT_SOURCE_DIR}/resources/chess/w_knight.svg
            ${PROJECT_SOURCE_DIR}/resources/chess/w_pawn.svg
            ${PROJECT_SOURCE_DIR}/resources/chess/w_queen.svg
            ${PROJECT_SOURCE_DIR}/resources/chess/w_rook.svg
)

target_link_libraries(csrt_ui
        PUBLIC
            Qt6::Widgets
            csrt_presentation
            # DEPRECATED: stats_painter.h and explorer_tblview.h still include models/datatypes.h.
            csrt_legacy_models
        PRIVATE
            Qt6::Svg
            Qt6::SvgWidgets
)

target_include_directories(csrt_ui PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)
