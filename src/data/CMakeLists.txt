# Data Layer Library
add_library(csrt_data STATIC
    # Explorer
    explorer/lichess_explorer_service.cpp
    explorer/lichess_explorer_service.h
    explorer/lichess_explorer_parser.cpp
    explorer/lichess_explorer_parser.h
    explorer/lichess_request_builder.cpp
    explorer/lichess_request_builder.h

    # Repertoire
    repertoire/file_repertoire_repository.cpp
    repertoire/file_repertoire_repository.h
    repertoire/repertoire_json.cpp
    repertoire/repertoire_json.h

    # Utils
    utils/env_loader.h
)

# Data depends on app (ADR-0001), and reaches the domain through it. LichessExplorerService implements app's
# OpeningExplorer port.
target_link_libraries(csrt_data PUBLIC
    Qt6::Core
    Qt6::Network  # lichess_explorer_service.h holds a QNetworkAccessManager
    csrt_app
)

target_include_directories(csrt_data PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
