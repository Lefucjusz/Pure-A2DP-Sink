add_library(utils STATIC)

target_include_directories(utils
    PUBLIC
       ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_sources(utils
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src/bit_reader.c
)
