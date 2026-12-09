add_library(csrt_domain STATIC
    # Notation
    notation/arrow.h
    notation/colour.h
    notation/fen.cpp
    notation/fen.h
    notation/square.h
    notation/uci_move.cpp
    notation/uci_move.h

    # Position
    notation/position_key.cpp
    notation/position_key.h

    # Explorer
    explorer/move_data.h
    explorer/position_moves.h
    explorer/position_stats.h

    # Chess
    chess/piece.h
    chess/board.cpp
    chess/board.h
    chess/moves.cpp
    chess/moves.h

    # Repertoire
    repertoire/position_graph.cpp
    repertoire/position_graph.h
    repertoire/repertoire.h
)

# PRIVATE: the chess library stays inside the domain (ADR-0007). No domain header may include
# chess.hpp, and no other target can find it. The domain uses no Qt.
target_link_libraries(csrt_domain PRIVATE
    chess_library
)

target_include_directories(csrt_domain PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
