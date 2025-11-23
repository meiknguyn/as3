# CMakeLists.txt for ENSC 351 Assignment 3: Beat-Box
# Per §2: Folder Structure - Build system configuration
# Builds executable named 'beatbox' and handles deployment

cmake_minimum_required(VERSION 3.10)
project(BeatBox C)

# Set C standard
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Compiler flags
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -g -D_POSIX_C_SOURCE=200809L")

# Cross-compilation toolchain (for BeagleBone Black)
# Per assignment specification - use aarch64-linux-gnu- toolchain
set(CROSS_TOOL "aarch64-linux-gnu-")
set(CMAKE_C_COMPILER ${CROSS_TOOL}gcc)
set(CMAKE_CXX_COMPILER ${CROSS_TOOL}g++)

# Source files
set(SOURCES
    src/main.c
    src/audioMixer.c
    src/beatGenerator.c
    src/inputController.c
    src/udpServer.c
    src/periodTimer.c
    src/HAL/gpio.c
    src/HAL/adc.c
)

# Include directories
include_directories(src)

# Create executable
add_executable(beatbox ${SOURCES})

# Link libraries
target_link_libraries(beatbox pthread asound)

# Deployment paths (per assignment specification)
set(HOME $ENV{HOME})
set(PUBDIR "${HOME}/ensc351/public/myApps")
set(WAVDIR "${PUBDIR}/beatbox-wav-files")
set(SERVERDIR "${PUBDIR}/beatbox-server-copy")

# Custom target to deploy executable
add_custom_target(deploy
    COMMAND mkdir -p ${PUBDIR}
    COMMAND cp $<TARGET_FILE:beatbox> ${PUBDIR}/beatbox
    COMMAND chmod +x ${PUBDIR}/beatbox
    COMMENT "Deploying beatbox executable to ${PUBDIR}"
    DEPENDS beatbox
)

# Custom target to deploy wave files
add_custom_target(deploy-wav
    COMMAND mkdir -p ${WAVDIR}
    COMMAND cp wave-files/*.wav ${WAVDIR}/ 2>/dev/null || true
    COMMENT "Deploying wave files to ${WAVDIR}"
)

# Custom target to deploy NodeJS server
add_custom_target(deploy-server
    COMMAND mkdir -p ${SERVERDIR}
    COMMAND cp -r beatbox-server/* ${SERVERDIR}/
    COMMENT "Deploying NodeJS server to ${SERVERDIR}"
)

# Combined deployment target
add_custom_target(deploy-all
    DEPENDS deploy deploy-wav deploy-server
    COMMENT "Deploying all components"
)

# Print deployment information
message(STATUS "Build configuration:")
message(STATUS "  Executable: beatbox")
message(STATUS "  Deploy executable to: ${PUBDIR}")
message(STATUS "  Deploy wave files to: ${WAVDIR}")
message(STATUS "  Deploy server to: ${SERVERDIR}")

