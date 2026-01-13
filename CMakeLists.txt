cmake_minimum_required(VERSION 3.22)

#
# This file is generated only once,
# and is not re-generated if converter is called multiple times.
#
# User is free to modify the file as much as necessary
#

# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)


# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# Set the project name
set(CMAKE_PROJECT_NAME Sensor_to_N2K_PCB_V1.0_Test_5_dummy_N2K_data)

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
project(${CMAKE_PROJECT_NAME})
message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable CMake support for ASM, C, and C++ languages
enable_language(C CXX ASM)

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME})

# Add STM32CubeMX generated sources
add_subdirectory(cmake/stm32cubemx)

# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined library search paths
)

# Add sources to executable
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    # User application and library sources

    Core/Libs/NMEA2000-master/NMEA2000.cpp
    Core/Libs/NMEA2000-master/N2kDeviceList.cpp
    Core/Libs/NMEA2000-master/N2kGroupFunction.cpp
    Core/Libs/NMEA2000-master/N2kGroupFunctionDefaultHandlers.cpp
    Core/Libs/NMEA2000-master/N2kMaretron.cpp
    Core/Libs/NMEA2000-master/N2kMessages.cpp
    Core/Libs/NMEA2000-master/N2kMsg.cpp
    Core/Libs/NMEA2000-master/N2kStream.cpp
    Core/Libs/NMEA2000-master/N2kTimer.cpp
    Core/Libs/NMEA2000-master/Seasmart.cpp

    Core/Libs/NMEA2000_STM32-master/NMEA2000_STM32.cpp
    Core/Libs/NMEA2000_STM32-master/N2kStream_STM32.cpp

    Core/Libs/STM32_CAN-main/STM32_CAN.cpp
    Core/Libs/STM32_CAN-main/scheduler.cpp
)

# Derive C++ stdlib include dirs (keeps clangd happy on bare-metal toolchains)
get_filename_component(_cxx_bin_dir ${CMAKE_CXX_COMPILER} DIRECTORY)
get_filename_component(_cxx_root ${_cxx_bin_dir}/.. ABSOLUTE)
set(_gcc_ver ${CMAKE_CXX_COMPILER_VERSION})
if(_gcc_ver)
    string(REGEX MATCH "^[0-9]+\\.[0-9]+\\.[0-9]+" _gcc_ver ${_gcc_ver})
else()
    set(_gcc_ver "13.3.1")
endif()

set(_stdlib_inc_raw
    ${_cxx_root}/arm-none-eabi/include/c++/${_gcc_ver}
    ${_cxx_root}/arm-none-eabi/include/c++/${_gcc_ver}/arm-none-eabi
    ${_cxx_root}/lib/gcc/arm-none-eabi/${_gcc_ver}/include
    ${_cxx_root}/lib/gcc/arm-none-eabi/${_gcc_ver}/include-fixed
    ${_cxx_root}/arm-none-eabi/include
)
set(_stdlib_inc)
foreach(_dir IN LISTS _stdlib_inc_raw)
    if(EXISTS ${_dir})
        list(APPEND _stdlib_inc ${_dir})
    endif()
endforeach()

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # User include paths
    ${CMAKE_SOURCE_DIR}/Core/Inc
    ${CMAKE_SOURCE_DIR}/Core/Libs/NMEA2000-master
    ${CMAKE_SOURCE_DIR}/Core/Libs/NMEA2000_STM32-master
    ${CMAKE_SOURCE_DIR}/Core/Libs/STM32_CAN-main
    ${CMAKE_SOURCE_DIR}/Drivers/CMSIS/Include
    ${CMAKE_SOURCE_DIR}/Drivers/STM32F1xx_HAL_Driver/Inc

    # Toolchain C++ stdlib (needed for editors to find <cstring>, etc.)
    ${_stdlib_inc}
)

# Add project symbols (macros)
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined symbols
)

# Remove wrong libob.a library dependency when using cpp files
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

# Add linked libraries
target_link_libraries(${CMAKE_PROJECT_NAME}
    stm32cubemx

    # Add user defined libraries
)
