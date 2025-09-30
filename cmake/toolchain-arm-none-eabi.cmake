set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)
set(CMAKE_SYSTEM_VERSION 1)

set(TOOLCHAIN_PREFIX "arm-none-eabi")

# Specify the cross compiler
if(WIN32)
    set(CMAKE_C_COMPILER "${TOOLCHAIN_PATH}/bin/${TOOLCHAIN_PREFIX}-gcc.exe" CACHE INTERNAL "")
    set(CMAKE_CXX_COMPILER "${TOOLCHAIN_PATH}/bin/${TOOLCHAIN_PREFIX}-g++.exe" CACHE INTERNAL "")
    # Use LTO-enabled tools
    set(CMAKE_AR "${TOOLCHAIN_PATH}/bin/${TOOLCHAIN_PREFIX}-gcc-ar.exe" CACHE INTERNAL "")
    set(CMAKE_RANLIB "${TOOLCHAIN_PATH}/bin/${TOOLCHAIN_PREFIX}-gcc-ranlib.exe" CACHE INTERNAL "")
    set(CMAKE_NM "${TOOLCHAIN_PATH}/bin/${TOOLCHAIN_PREFIX}-gcc-nm.exe" CACHE INTERNAL "")
else()
    set(CMAKE_C_COMPILER "${TOOLCHAIN_PATH}/bin/${TOOLCHAIN_PREFIX}-gcc" CACHE INTERNAL "")
    set(CMAKE_CXX_COMPILER "${TOOLCHAIN_PATH}/bin/${TOOLCHAIN_PREFIX}-g++" CACHE INTERNAL "")
    # Use LTO-enabled tools
    set(CMAKE_AR "${TOOLCHAIN_PATH}/bin/${TOOLCHAIN_PREFIX}-gcc-ar" CACHE INTERNAL "")
    set(CMAKE_RANLIB "${TOOLCHAIN_PATH}/bin/${TOOLCHAIN_PREFIX}-gcc-ranlib" CACHE INTERNAL "")
    set(CMAKE_NM "${TOOLCHAIN_PATH}/bin/${TOOLCHAIN_PREFIX}-gcc-nm" CACHE INTERNAL "")
endif()

# Where is the target environment
set(CMAKE_FIND_ROOT_PATH "${TOOLCHAIN_PATH}/${TOOLCHAIN_PREFIX}")

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)    # Search for programs in the build host directories
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY BOTH)     # For libraries and headers in the target directories
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)

set(CMAKE_OBJSIZE "${TOOLCHAIN_PATH}/bin/arm-none-eabi-size")
set(CMAKE_OBJCOPY "${TOOLCHAIN_PATH}/bin/arm-none-eabi-objcopy")

set(COMMON_FLAGS "-mcpu=cortex-m7 -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb")
set(COMPILER_FLAGS "-fsingle-precision-constant -ffunction-sections -fdata-sections -ffast-math -fstrict-aliasing")
set(LINKER_FLAGS "-nostdlib -nostartfiles --specs=nosys.specs -Wl,--gc-sections -Wl,--sort-section=alignment")

# General build flags
set(CMAKE_C_FLAGS "${COMMON_FLAGS} ${COMPILER_FLAGS}" CACHE INTERNAL "")
set(CMAKE_ASM_FLAGS "${COMMON_FLAGS}" CACHE INTERNAL "")
set(CMAKE_EXE_LINKER_FLAGS "${COMMON_FLAGS} ${LINKER_FLAGS}" CACHE INTERNAL "")

# Options for Debug build
set(CMAKE_C_FLAGS_DEBUG "-O0 -ggdb3 -DDEBUG" CACHE INTERNAL "")
set(CMAKE_ASM_FLAGS_DEBUG "-ggdb3 -DDEBUG" CACHE INTERNAL "")
set(CMAKE_EXE_LINKER_FLAGS_DEBUG "" CACHE INTERNAL "")

# Flags for RelWithDebInfo build
set(CMAKE_C_FLAGS_RELWITHDEBINFO "-O1 -ggdb3" CACHE INTERNAL "")
set(CMAKE_ASM_FLAGS_RELWITHDEBINFO "-ggdb3" CACHE INTERNAL "")
set(CMAKE_EXE_LINKER_FLAGS_RELWITHDEBINFO "" CACHE INTERNAL "")

# Options for Release build
set(CMAKE_C_FLAGS_RELEASE "-O3 -flto" CACHE INTERNAL "")
set(CMAKE_ASM_FLAGS_RELEASE "" CACHE INTERNAL "")
set(CMAKE_EXE_LINKER_FLAGS_RELEASE "-flto" CACHE INTERNAL "")
