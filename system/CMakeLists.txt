add_library(system STATIC)

target_sources(system
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/system.c
)

target_include_directories(system
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(system
    PRIVATE
        board
)
