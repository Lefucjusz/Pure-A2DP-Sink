add_library(sdk STATIC)

target_sources(sdk
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/device/startup_mimxrt1051.c
        ${CMAKE_CURRENT_SOURCE_DIR}/device/system_MIMXRT1051.c
        ${CMAKE_CURRENT_SOURCE_DIR}/drivers/fsl_cache.c
        ${CMAKE_CURRENT_SOURCE_DIR}/drivers/fsl_clock.c
        ${CMAKE_CURRENT_SOURCE_DIR}/drivers/fsl_common.c
        ${CMAKE_CURRENT_SOURCE_DIR}/drivers/fsl_common_arm.c
        ${CMAKE_CURRENT_SOURCE_DIR}/drivers/fsl_dcdc.c
        ${CMAKE_CURRENT_SOURCE_DIR}/drivers/fsl_dmamux.c
        ${CMAKE_CURRENT_SOURCE_DIR}/drivers/fsl_edma.c
        ${CMAKE_CURRENT_SOURCE_DIR}/drivers/fsl_gpc.c
        ${CMAKE_CURRENT_SOURCE_DIR}/drivers/fsl_gpio.c
        ${CMAKE_CURRENT_SOURCE_DIR}/drivers/fsl_lpi2c.c
        ${CMAKE_CURRENT_SOURCE_DIR}/drivers/fsl_lpuart.c
        ${CMAKE_CURRENT_SOURCE_DIR}/drivers/fsl_lpuart_edma.c
        ${CMAKE_CURRENT_SOURCE_DIR}/drivers/fsl_pit.c
        ${CMAKE_CURRENT_SOURCE_DIR}/drivers/fsl_pmu.c
        ${CMAKE_CURRENT_SOURCE_DIR}/drivers/fsl_sai.c
        ${CMAKE_CURRENT_SOURCE_DIR}/drivers/fsl_sai_edma.c
)

target_include_directories(sdk
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/device
        ${CMAKE_CURRENT_SOURCE_DIR}/drivers
)

target_link_libraries(sdk
    PUBLIC
        cmsis
)
