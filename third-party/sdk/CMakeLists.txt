add_library(sdk STATIC)

target_sources(sdk
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/components/lists/fsl_component_generic_list.c
        ${CMAKE_CURRENT_SOURCE_DIR}/components/osa/fsl_os_abstraction_bm.c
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
        ${CMAKE_CURRENT_SOURCE_DIR}/drivers/fsl_usdhc.c
        ${CMAKE_CURRENT_SOURCE_DIR}/sdmmc/fsl_mmc.c
        ${CMAKE_CURRENT_SOURCE_DIR}/sdmmc/fsl_sdmmc_common.c
        ${CMAKE_CURRENT_SOURCE_DIR}/sdmmc/fsl_sdmmc_host.c
        ${CMAKE_CURRENT_SOURCE_DIR}/sdmmc/fsl_sdmmc_osa.c
)

target_include_directories(sdk
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/components/lists
        ${CMAKE_CURRENT_SOURCE_DIR}/components/osa
        ${CMAKE_CURRENT_SOURCE_DIR}/device
        ${CMAKE_CURRENT_SOURCE_DIR}/drivers
        ${CMAKE_CURRENT_SOURCE_DIR}/sdmmc
)

target_link_libraries(sdk
    PUBLIC
        cmsis
)
