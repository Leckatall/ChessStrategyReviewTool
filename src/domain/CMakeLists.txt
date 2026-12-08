add_library(csrt_domain STATIC
    # Types
    types/fen.cpp
    types/fen.h
    types/square.h
    types/uci_move.cpp
    types/uci_move.h

    # Position
    types/position_key.cpp
    types/position_key.h

    # Explorer
    explorer/move_data.h
    explorer/position_moves.h
    explorer/position_stats.h

    # Chess
    chess/arrow.h
    chess/piece.cpp
    chess/piece.h
    chess/board.cpp
    chess/board.h
    chess/moves.cpp
    chess/moves.h

    # Repertoire
    repertoire/position_graph.cpp
    repertoire/position_graph.h
)

# PRIVATE: the chess library stays inside the domain (ADR-0007). No domain header may include
# chess.hpp, and no other target can find it. The domain uses no Qt.
target_link_libraries(csrt_domain PRIVATE
    chess_library
)

target_include_directories(csrt_domain PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
