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
set(FAKE_OPENING_EXPLORER support/fake_opening_explorer.h)
set(SQUARES support/squares.h)
set(FAKE_REPERTOIRE_REPOSITORY support/fake_repertoire_repository.h)
set(REPERTOIRES support/repertoires.cpp support/repertoires.h)
set(OWNER_SNAPSHOT support/owner_snapshot.h)
set(WORKING_COPIES support/working_copies.h)

# domain
create_test(test_board
    SOURCES domain/test_board.cpp ${POSITIONS} ${SQUARES}
    LIBS csrt_domain
)
create_test(test_square
    SOURCES domain/test_square.cpp
    LIBS csrt_domain
)
create_test(test_position_key
    SOURCES domain/test_position_key.cpp
    LIBS csrt_domain
)
create_test(test_fen
    SOURCES domain/test_fen.cpp
    LIBS csrt_domain
)
create_test(test_uci_move
    SOURCES domain/test_uci_move.cpp
    LIBS csrt_domain
)
create_test(test_moves
    SOURCES domain/test_moves.cpp ${POSITIONS}
    LIBS csrt_domain
)
create_test(test_position_graph
    SOURCES domain/test_position_graph.cpp ${POSITIONS}
    LIBS csrt_domain
)
create_test(test_repertoire
    SOURCES domain/test_repertoire.cpp
    LIBS csrt_domain
)

# app
create_test(test_explore_position
    SOURCES app/test_explore_position.cpp ${FAKE_OPENING_EXPLORER} ${POSITIONS}
    LIBS csrt_app
)
create_test(test_explorer_session
    SOURCES app/test_explorer_session.cpp ${FAKE_OPENING_EXPLORER} ${POSITIONS}
    LIBS csrt_app
)
create_test(test_play_on_board
    SOURCES app/test_play_on_board.cpp ${SQUARES}
    LIBS csrt_app
)
create_test(test_session
    SOURCES app/test_session.cpp ${POSITIONS}
    LIBS csrt_app
)
create_test(test_session_repertoire
    SOURCES app/test_session_repertoire.cpp
        ${FAKE_REPERTOIRE_REPOSITORY} ${REPERTOIRES} ${OWNER_SNAPSHOT} ${WORKING_COPIES}
        ${POSITIONS}
    LIBS csrt_app
)
create_test(test_manage_repertoire_file
    SOURCES app/test_manage_repertoire_file.cpp
        ${FAKE_REPERTOIRE_REPOSITORY} ${REPERTOIRES} ${WORKING_COPIES} ${OWNER_SNAPSHOT}
        ${POSITIONS}
    LIBS csrt_app
)
create_test(test_navigation_with_repertoire
    SOURCES app/test_navigation_with_repertoire.cpp
        ${FAKE_REPERTOIRE_REPOSITORY} ${REPERTOIRES} ${WORKING_COPIES} ${OWNER_SNAPSHOT}
        ${POSITIONS} ${SQUARES}
    LIBS csrt_app
)

# data
create_test(test_lichess_explorer_parser
    SOURCES data/test_lichess_explorer_parser.cpp
    LIBS csrt_data
)
create_test(test_repertoire_json
    SOURCES data/test_repertoire_json.cpp
    LIBS csrt_data
)
create_test(test_file_repertoire_repository
    SOURCES data/test_file_repertoire_repository.cpp
    LIBS csrt_data
)

# presentation
create_test(test_board_vm
    SOURCES presentation/test_board_vm.cpp ${SQUARES}
    LIBS csrt_presentation csrt_app
)
create_test(test_explorer_table_model
    SOURCES presentation/test_explorer_table_model.cpp ${POSITIONS}
    LIBS csrt_presentation
)
create_test(test_explorer_vm
    SOURCES presentation/test_explorer_vm.cpp ${FAKE_OPENING_EXPLORER} ${POSITIONS}
    LIBS csrt_presentation csrt_app
)
create_test(test_repertoire_file_vm
    SOURCES presentation/test_repertoire_file_vm.cpp
        ${FAKE_REPERTOIRE_REPOSITORY} ${REPERTOIRES} ${WORKING_COPIES} ${OWNER_SNAPSHOT}
        ${POSITIONS}
    LIBS csrt_presentation csrt_app
)
create_test(test_file_commands_on_views
    SOURCES presentation/test_file_commands_on_views.cpp
        ${FAKE_REPERTOIRE_REPOSITORY} ${FAKE_OPENING_EXPLORER} ${REPERTOIRES} ${WORKING_COPIES}
        ${OWNER_SNAPSHOT} ${POSITIONS} ${SQUARES}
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
create_test(test_main_window
    SOURCES ui/test_main_window.cpp
        ${FAKE_REPERTOIRE_REPOSITORY} ${FAKE_OPENING_EXPLORER} ${REPERTOIRES} ${WORKING_COPIES}
        ${OWNER_SNAPSHOT} ${POSITIONS} ${SQUARES}
    LIBS csrt_ui
)
create_test(test_qt_file_dialogs
    SOURCES ui/test_qt_file_dialogs.cpp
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
