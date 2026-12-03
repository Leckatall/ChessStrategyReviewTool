# Data Layer Library
add_library(csrt_data STATIC
    # Explorer
    explorer/lichess_explorer_service.cpp
    explorer/lichess_explorer_service.h
    explorer/lichess_explorer_parser.cpp
    explorer/lichess_explorer_parser.h
    explorer/lichess_request_builder.cpp
    explorer/lichess_request_builder.h

    # Persistence
    persistence/QJson_parser.cpp
    persistence/QJson_parser.h
    # DEPRECATED: RepertoireService is a use case and belongs in app (ADR-0001 debt).
    persistence/repertoire_service.cpp
    persistence/repertoire_service.h
    persistence/repertoire_persistence.cpp
    persistence/repertoire_persistence.h
    persistence/qt_serialization.cpp
    persistence/qt_serialization.h

    # Utils
    utils/env_loader.h
)

# Data depends on app (ADR-0001), and reaches the domain through it. Nothing in data uses app yet.
target_link_libraries(csrt_data PUBLIC
    Qt6::Core
    Qt6::Network  # lichess_explorer_service.h holds a QNetworkAccessManager
    csrt_app
    # DEPRECATED: lichess_explorer_service.h still includes models/datatypes.h.
    csrt_legacy_models
)

target_include_directories(csrt_data PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
