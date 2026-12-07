# Creates a Qt Test executable that links only LIBS: the layer under test, plus any of that layer's dependencies whose types the test names.
function(create_test test_name)
    cmake_parse_arguments(PARSE_ARGV 1 TEST "" "" "SOURCES;LIBS")
    add_executable(${test_name} ${TEST_SOURCES} test_utils.cpp test_utils.h)
    target_link_libraries(${test_name} PRIVATE Qt6::Test ${TEST_LIBS})
    target_include_directories(${test_name} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    add_test(NAME ${test_name} COMMAND ${test_name})
    # Lets ctest run from any shell: Qt's DLLs are found and widget tests need no display.
    set_tests_properties(${test_name} PROPERTIES
        ENVIRONMENT_MODIFICATION "PATH=path_list_prepend:$<TARGET_FILE_DIR:Qt6::Core>;QT_QPA_PLATFORM=set:offscreen"
    )
endfunction()

create_test(test_persistence
    SOURCES unit/test_repertoire_persistence.cpp unit/test_repertoire_persistence.h
    LIBS csrt_data
)
create_test(test_lichess_explorer_parser
    SOURCES unit/data/test_lichess_explorer_parser.cpp unit/data/test_lichess_explorer_parser.h
    LIBS csrt_data
)
create_test(test_moves_deck_widget
    SOURCES unit/ui/test_moves_deck_widget.cpp unit/ui/test_moves_deck_widget.h
    LIBS csrt_ui
)
create_test(test_explore_position
    SOURCES unit/app/test_explore_position.cpp unit/app/test_explore_position.h support/fake_opening_explorer.h
    LIBS csrt_app
)
create_test(test_repertoire_viewmodel
    SOURCES unit/presentation/test_repertoire_viewmodel.cpp unit/presentation/test_repertoire_viewmodel.h
    LIBS csrt_presentation csrt_app
)
create_test(test_resources
    SOURCES unit/test_resources.cpp unit/test_resources.h
    LIBS csrt_ui
)
create_test(test_square_primitive
    SOURCES unit/domain/test_square_primitive.cpp unit/domain/test_square_primitive.h
    LIBS csrt_domain
)
create_test(test_board
    SOURCES unit/domain/test_board.cpp unit/domain/test_board.h
    LIBS csrt_domain
)
create_test(test_play_on_board
    SOURCES unit/app/test_play_on_board.cpp unit/app/test_play_on_board.h
    LIBS csrt_app
)
create_test(test_board_viewmodel
    SOURCES unit/presentation/test_board_viewmodel.cpp unit/presentation/test_board_viewmodel.h
    LIBS csrt_presentation csrt_app
)
create_test(test_square_layout
    SOURCES unit/ui/test_square_layout.cpp unit/ui/test_square_layout.h
    LIBS csrt_ui
)
create_test(test_board_graphics_view
    SOURCES unit/ui/test_board_graphics_view.cpp unit/ui/test_board_graphics_view.h
    LIBS csrt_ui
)
create_test(test_board_style
    SOURCES unit/ui/test_board_style.cpp unit/ui/test_board_style.h
    LIBS csrt_ui
)
create_test(test_explorer_table_model
    SOURCES unit/presentation/test_explorer_table_model.cpp unit/presentation/test_explorer_table_model.h
    LIBS csrt_presentation
)
create_test(test_explorer_viewmodel
    SOURCES unit/presentation/test_explorer_viewmodel.cpp unit/presentation/test_explorer_viewmodel.h support/fake_opening_explorer.h
    LIBS csrt_presentation csrt_app
)
create_test(test_explorer_component
    SOURCES unit/ui/test_explorer_component.cpp unit/ui/test_explorer_component.h support/fake_opening_explorer.h
    LIBS csrt_ui
)
# DEPRECATED: a presentation test links data because RepertoireSelectionViewmodel takes a concrete data-layer
# class (ADR-0001 debt).
# The test builds a RepertoirePersistence for the view model, so it names data types directly.
create_test(test_repertoire_selection_viewmodel
    SOURCES unit/presentation/test_repertoire_selection_viewmodel.cpp unit/presentation/test_repertoire_selection_viewmodel.h
    LIBS csrt_presentation csrt_data
)
