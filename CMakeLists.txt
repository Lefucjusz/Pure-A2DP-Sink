cmake_minimum_required(VERSION 3.14)

project(PureA2DPSink LANGUAGES C ASM)

add_executable(${CMAKE_PROJECT_NAME})

# If build type not passed assume it is Debug
if(CMAKE_BUILD_TYPE STREQUAL "")
    set(CMAKE_BUILD_TYPE Debug)
    message(STATUS "CMAKE_BUILD_TYPE not set, assuming Debug build")
endif()

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

add_compile_definitions(
        FSL_SDK_ENABLE_DRIVER_CACHE_CONTROL=1
        __STARTUP_INITIALIZE_NONCACHEDATA
        XIP_EXTERNAL_FLASH=0
        CPU_MIMXRT1051DVL6B
        __MCUXPRESSO
        __USE_CMSIS
        SKIP_SYSCLK_INIT
        SDRAM_MPU_INIT
        __FPU_PRESENT
        XIP_BOOT_HEADER_ENABLE=1
        XIP_BOOT_HEADER_DCD_ENABLE=0
)

add_subdirectory(app)
add_subdirectory(board)
add_subdirectory(platform)
add_subdirectory(runtime)
add_subdirectory(system)
add_subdirectory(third-party)
add_subdirectory(utils)
add_subdirectory(logger)

target_sources(${CMAKE_PROJECT_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/main.c
)

target_compile_options(${CMAKE_PROJECT_NAME} # TODO this should be applied globally
    PRIVATE
        -std=gnu11
        -MMD
        -MP
        -Wall
        -Wextra
)

set_target_properties(${CMAKE_PROJECT_NAME} PROPERTIES SUFFIX ".elf")

set(LDSCRIPTS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/ldscripts")
target_link_options(${CMAKE_PROJECT_NAME}
    PRIVATE
        -Wl,-Map=${PROJECT_BINARY_DIR}/${CMAKE_PROJECT_NAME}.map
        -Wl,-print-memory-usage
        -T${LDSCRIPTS_DIR}/libs.ld
        -T${LDSCRIPTS_DIR}/memory_T6.ld
        -T${LDSCRIPTS_DIR}/sections.ld
)

target_link_libraries(${CMAKE_PROJECT_NAME}
    PRIVATE
        app
        board
        runtime
        system
        btstack
)

# Create binary file for flashing
add_custom_command(TARGET ${CMAKE_PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${CMAKE_PROJECT_NAME}> ${CMAKE_PROJECT_NAME}.bin
)
