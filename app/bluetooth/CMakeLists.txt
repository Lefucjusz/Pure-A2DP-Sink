add_library(bluetooth STATIC)

target_sources(bluetooth
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/a2dp.c
        ${CMAKE_CURRENT_SOURCE_DIR}/a2dp_aac.c
        ${CMAKE_CURRENT_SOURCE_DIR}/avrcp.c
        ${CMAKE_CURRENT_SOURCE_DIR}/bluetooth.c
        ${CMAKE_CURRENT_SOURCE_DIR}/bluetooth_i2s.c
        ${CMAKE_CURRENT_SOURCE_DIR}/sdp.c
)

target_include_directories(bluetooth
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(bluetooth
    PRIVATE
        board
        btstack
        system
        platform
        utils
        libhelix-aac
)
