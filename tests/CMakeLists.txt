# Creates a Qt Test executable that links only LIBS: the layer under test, plus any of that layer's dependencies whose types the test names.
function(create_test test_name)
    cmake_parse_arguments(PARSE_ARGV 1 TEST "" "" "SOURCES;LIBS")
    add_executable(${test_name} ${TEST_SOURCES})
    target_link_libraries(${test_name} PRIVATE Qt6::Test ${TEST_LIBS})
    target_include_directories(${test_name} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    add_test(NAME ${test_name} COMMAND ${test_name})
    # Lets ctest run from any shell: Qt's DLLs are found and widget tests need no display.
    set_tests_properties(${test_name} PROPERTIES
        ENVIRONMENT_MODIFICATION "PATH=path_list_prepend:$<TARGET_FILE_DIR:Qt6::Core>;QT_QPA_PLATFORM=set:offscreen"
    )
endfunction()

# Support code shared by several tests; a test that uses it adds it to its SOURCES.
set(POSITIONS support/positions.cpp support/positions.h)
set(REPERTOIRE_BUILDERS support/repertoire_builders.cpp support/repertoire_builders.h ${POSITIONS})
set(FAKE_OPENING_EXPLORER support/fake_opening_explorer.h)
set(SQUARES support/squares.h)

# domain
create_test(test_board
    SOURCES domain/test_board.cpp ${POSITIONS} ${SQUARES}
    LIBS csrt_domain
)
create_test(test_square_primitive
    SOURCES domain/test_square_primitive.cpp
    LIBS csrt_domain
)

# app
create_test(test_explore_position
    SOURCES app/test_explore_position.cpp ${FAKE_OPENING_EXPLORER} ${POSITIONS}
    LIBS csrt_app
)
create_test(test_play_on_board
    SOURCES app/test_play_on_board.cpp ${SQUARES}
    LIBS csrt_app
)

# data
create_test(test_lichess_explorer_parser
    SOURCES data/test_lichess_explorer_parser.cpp
    LIBS csrt_data
)
create_test(test_repertoire_persistence
    SOURCES data/test_repertoire_persistence.cpp ${REPERTOIRE_BUILDERS}
    LIBS csrt_data
)

# presentation
create_test(test_board_viewmodel
    SOURCES presentation/test_board_viewmodel.cpp ${SQUARES}
    LIBS csrt_presentation csrt_app
)
create_test(test_explorer_table_model
    SOURCES presentation/test_explorer_table_model.cpp ${POSITIONS}
    LIBS csrt_presentation
)
create_test(test_explorer_viewmodel
    SOURCES presentation/test_explorer_viewmodel.cpp ${FAKE_OPENING_EXPLORER} ${POSITIONS}
    LIBS csrt_presentation csrt_app
)
# DEPRECATED: a presentation test links data because RepertoireSelectionViewmodel takes a concrete data-layer
# class (ADR-0001 debt).
# The test builds a RepertoirePersistence for the view model, so it names data types directly.
create_test(test_repertoire_selection_viewmodel
    SOURCES presentation/test_repertoire_selection_viewmodel.cpp ${REPERTOIRE_BUILDERS}
    LIBS csrt_presentation csrt_data
)
create_test(test_repertoire_viewmodel
    SOURCES presentation/test_repertoire_viewmodel.cpp ${REPERTOIRE_BUILDERS}
    LIBS csrt_presentation csrt_app
)

# ui
create_test(test_board_graphics_view
    SOURCES ui/test_board_graphics_view.cpp ${SQUARES}
    LIBS csrt_ui
)
create_test(test_board_style
    SOURCES ui/test_board_style.cpp
    LIBS csrt_ui
)
create_test(test_explorer_component
    SOURCES ui/test_explorer_component.cpp ${FAKE_OPENING_EXPLORER} ${POSITIONS}
    LIBS csrt_ui
)
create_test(test_moves_deck_widget
    SOURCES ui/test_moves_deck_widget.cpp
    LIBS csrt_ui
)
create_test(test_resources
    SOURCES ui/test_resources.cpp
    LIBS csrt_ui
)
create_test(test_square_layout
    SOURCES ui/test_square_layout.cpp
    LIBS csrt_ui
)
