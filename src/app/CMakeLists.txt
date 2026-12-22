# App Layer Library
add_library(csrt_app STATIC
    session/explorer_session.cpp
    session/explorer_session.h
    session/session.cpp
    session/session.h
    session/session_repertoire.cpp
    session/session_repertoire.h

    # Ports
    ports/opening_explorer.h
    ports/repertoire_repository.h

    # Use cases
    usecases/confirmation.h
    usecases/explore_position.cpp
    usecases/explore_position.h
    usecases/manage_repertoire_file.cpp
    usecases/manage_repertoire_file.h
    usecases/play_on_board.cpp
    usecases/play_on_board.h
)

target_link_libraries(csrt_app PUBLIC
    Qt6::Core
    csrt_domain
)

target_include_directories(csrt_app PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
