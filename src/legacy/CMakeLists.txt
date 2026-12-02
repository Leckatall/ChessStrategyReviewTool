# DEPRECATED: csrt::models (models/datatypes.h) predates the layers. Replace its uses with csrt::domain types, then delete this target.
add_library(csrt_legacy_models INTERFACE
    models/datatypes.h
)

target_link_libraries(csrt_legacy_models INTERFACE
    Qt6::Core
    chess_library
)

target_include_directories(csrt_legacy_models INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
)
