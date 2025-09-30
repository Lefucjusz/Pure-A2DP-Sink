add_library(platform STATIC)

target_sources(platform
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/hal_cpu.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/hal_time.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/hal_uart_dma.c
        ${CMAKE_CURRENT_SOURCE_DIR}/btstack/bluetooth_init_cc2564C_1.0.c
)

target_link_libraries(platform
    PRIVATE
        board
        system
        btstack
)
