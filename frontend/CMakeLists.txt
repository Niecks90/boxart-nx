cmake_minimum_required(VERSION 3.13)

set(PLATFORM_SWITCH ON CACHE BOOL "" FORCE)
set(USE_DEKO3D OFF CACHE BOOL "" FORCE)
set(USE_SDL2 ON CACHE BOOL "" FORCE)

set(BOREALIS_LIBRARY ${CMAKE_CURRENT_SOURCE_DIR}/borealis/library)

include(${BOREALIS_LIBRARY}/cmake/commonOption.cmake)
include(${BOREALIS_LIBRARY}/cmake/toolchain.cmake)

project(boxart-nx VERSION 2.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(PROJECT_AUTHOR "boxart-nx contributors")
set(PROJECT_TITLEID "010000000000B0A7")
set(PROJECT_ICON ${CMAKE_CURRENT_SOURCE_DIR}/borealis/resources/img/demo_icon.jpg)
set(BOREALIS_RESOURCES ${CMAKE_CURRENT_SOURCE_DIR}/borealis/resources)

find_program(GIT_EXECUTABLE git)
if (NOT GIT_EXECUTABLE)
    message(FATAL_ERROR "git is required to apply the Borealis Switch cursor guard")
endif ()
set(BOREALIS_SWITCH_CURSOR_PATCH ${CMAKE_CURRENT_SOURCE_DIR}/patches/borealis-switch-cursor-null-guard.patch)
execute_process(
    COMMAND ${GIT_EXECUTABLE} apply --check ${BOREALIS_SWITCH_CURSOR_PATCH}
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/borealis
    RESULT_VARIABLE BOREALIS_PATCH_CHECK
    OUTPUT_QUIET
    ERROR_QUIET
)
if (BOREALIS_PATCH_CHECK EQUAL 0)
    execute_process(
        COMMAND ${GIT_EXECUTABLE} apply ${BOREALIS_SWITCH_CURSOR_PATCH}
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/borealis
        RESULT_VARIABLE BOREALIS_PATCH_RESULT
    )
    if (NOT BOREALIS_PATCH_RESULT EQUAL 0)
        message(FATAL_ERROR "Failed to apply Borealis Switch cursor null-check patch")
    endif ()
else ()
    execute_process(
        COMMAND ${GIT_EXECUTABLE} apply --reverse --check ${BOREALIS_SWITCH_CURSOR_PATCH}
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/borealis
        RESULT_VARIABLE BOREALIS_PATCH_REVERSE_CHECK
        OUTPUT_QUIET
        ERROR_QUIET
    )
    if (NOT BOREALIS_PATCH_REVERSE_CHECK EQUAL 0)
        message(FATAL_ERROR "Borealis Switch cursor source does not match the expected patch revision")
    endif ()
endif ()

add_subdirectory(borealis/library)

set(CUSTOM_PORTLIBS "${DEVKITPRO}/portlibs/switch" CACHE PATH "Switch portlibs root")

set(FRONTEND_SOURCES
    src/main.cpp
    src/inventory.cpp
    src/jpeg_pipeline.cpp
    src/steamgriddb.cpp
    src/game_cell.cpp
    src/main_activity.cpp
    src/cover_select_activity.cpp
    src/switch_startup.c
)

add_executable(boxart-nx ${FRONTEND_SOURCES})

target_include_directories(boxart-nx PRIVATE
    src
    include
    ${BOREALIS_LIBRARY}/include
    ${BOREALIS_LIBRARY}/include/borealis/extern
    ${CUSTOM_PORTLIBS}/include
    ${DEVKITPRO}/portlibs/switch/include
    ${DEVKITPRO}/libnx/include
)

target_link_directories(boxart-nx PRIVATE
    ${CUSTOM_PORTLIBS}/lib
    ${DEVKITPRO}/portlibs/switch/lib
    ${DEVKITPRO}/libnx/lib
)

target_link_libraries(boxart-nx PRIVATE
    borealis
    turbojpeg
    curl
    webp
    z
    SDL2
    EGL
    glapi
    drm_nouveau
    nx
    m
)

# RomFS and NRO generation
add_custom_target(boxart-nx.nro ALL DEPENDS boxart-nx
    COMMAND ${NX_NACPTOOL_EXE} --create "boxart-nx" "${PROJECT_AUTHOR}" "${PROJECT_VERSION}" boxart-nx.nacp --titleid=${PROJECT_TITLEID}
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${BOREALIS_RESOURCES} ${CMAKE_CURRENT_BINARY_DIR}/resources
    COMMAND ${NX_ELF2NRO_EXE} $<TARGET_FILE:boxart-nx> boxart-nx.nro --icon=${PROJECT_ICON} --nacp=boxart-nx.nacp --romfsdir=${CMAKE_CURRENT_BINARY_DIR}/resources
)
