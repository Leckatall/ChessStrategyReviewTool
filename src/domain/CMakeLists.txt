add_library(csrt_domain STATIC
    # Types
    types/collections.cpp
    types/collections.h
    types/stats.cpp
    types/stats.h
    types/fen.cpp
    types/fen.h
    types/uci_move.cpp
    types/uci_move.h
    types/value_objects.h

    # Position
    types/position/position_key.cpp
    types/position/position_key.h
    types/position/position_graph.cpp
    types/position/position_graph.h
    types/position/position_stats.h
    types/position/position_record.h

    # Chess
    chess/primitives.h
    chess/piece.cpp
    chess/piece.h
    chess/board.cpp
    chess/board.h

    # Repertoire
    repertoire/repertoire.cpp
    repertoire/repertoire.h

    # Explorer
    explorer/iexplorer_service.cpp
    explorer/iexplorer_service.h

    # Utils
    utils/chess.h
)

# Both PUBLIC: domain headers include chess.hpp and use Q_DECLARE_METATYPE.
target_link_libraries(csrt_domain PUBLIC
    Qt6::Core
    chess_library
)

target_include_directories(csrt_domain PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
