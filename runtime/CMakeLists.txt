add_library(runtime OBJECT)

target_sources(runtime
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/memcpy-armv7m.S
        ${CMAKE_CURRENT_SOURCE_DIR}/syscalls.c
        ${CMAKE_CURRENT_SOURCE_DIR}/xip/fsl_flexspi_nor_boot.c
)

target_link_libraries(runtime
    PRIVATE
        board
        system
        logger
)
