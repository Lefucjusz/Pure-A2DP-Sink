add_library(logger STATIC)

target_sources(logger
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/SEGGER_RTT.c
        ${CMAKE_CURRENT_SOURCE_DIR}/SEGGER_RTT_ASM_ARMv7M.S
)

target_include_directories(logger
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)
