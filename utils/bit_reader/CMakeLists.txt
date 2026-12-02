add_library(bit_reader STATIC)

target_sources(bit_reader
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/bit_reader.c
)

target_include_directories(bit_reader
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)
