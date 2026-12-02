add_library(utils INTERFACE)

add_subdirectory(bit_reader) # TODO clean this up

target_include_directories(utils
    INTERFACE
       ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(utils
    INTERFACE
        bit_reader
)
