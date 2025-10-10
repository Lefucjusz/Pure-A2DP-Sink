add_library(board STATIC)

target_sources(board
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/board/board.c
        ${CMAKE_CURRENT_SOURCE_DIR}/bt_uart/board_bt_uart.c
        ${CMAKE_CURRENT_SOURCE_DIR}/clock_config/clock_config.c
        ${CMAKE_CURRENT_SOURCE_DIR}/emmc/board_emmc.c
        ${CMAKE_CURRENT_SOURCE_DIR}/i2c/board_i2c.c
        ${CMAKE_CURRENT_SOURCE_DIR}/i2s/board_i2s.c
        ${CMAKE_CURRENT_SOURCE_DIR}/max98090/board_max98090.c
        ${CMAKE_CURRENT_SOURCE_DIR}/peripherals/peripherals.c
        ${CMAKE_CURRENT_SOURCE_DIR}/pin_mux/pin_mux.c
        ${CMAKE_CURRENT_SOURCE_DIR}/sleep_mode/board_sleep_mode.c
)

target_include_directories(board
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/board
        ${CMAKE_CURRENT_SOURCE_DIR}/bt_uart
        ${CMAKE_CURRENT_SOURCE_DIR}/clock_config
        ${CMAKE_CURRENT_SOURCE_DIR}/emmc
        ${CMAKE_CURRENT_SOURCE_DIR}/i2c
        ${CMAKE_CURRENT_SOURCE_DIR}/i2s
        ${CMAKE_CURRENT_SOURCE_DIR}/max98090
        ${CMAKE_CURRENT_SOURCE_DIR}/peripherals
        ${CMAKE_CURRENT_SOURCE_DIR}/pin_mux
        ${CMAKE_CURRENT_SOURCE_DIR}/sleep_mode
)

target_link_libraries(board
    PUBLIC
        sdk
)
