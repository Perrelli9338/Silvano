cmake_minimum_required(VERSION 3.11)
project(Silvano C)

set(NCURSES_PATH "${CMAKE_CURRENT_SOURCE_DIR}/lib/PDCursesMod")

set(PDC_BUILD_DEMOS OFF CACHE BOOL "" FORCE)
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)

add_subdirectory("${NCURSES_PATH}")

add_executable(Silvano
        src/components.c
        src/components.h
        src/utils/window.c
        src/utils/window.h
        src/utils/input.c
        src/utils/input.h
        src/utils/colors.h
        src/utils/panic.h
        src/utils/panic.c
        src/utils/errors.h
)

target_include_directories(Silvano PRIVATE "${NCURSES_PATH}")

if(WIN32 OR MINGW OR MSYS)
    target_link_libraries(Silvano PRIVATE pdcurses winmm)
else()
    target_link_libraries(Silvano PRIVATE pdcurses)
endif()