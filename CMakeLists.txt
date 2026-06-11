cmake_minimum_required(VERSION 3.11)
project(Silvano C)

set(NCURSES_PATH "${CMAKE_CURRENT_SOURCE_DIR}/lib/PDCursesMod")
set(ERROR_MESSAGE "Library not found!")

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
)

target_include_directories(Silvano PRIVATE "${NCURSES_PATH}")

if(WIN32 OR MINGW OR MSYS)
    if(NOT EXISTS "${NCURSES_PATH}/wincon/pdcurses.a")
        message(FATAL_ERROR "${ERROR_MESSAGE}")
    endif()
    target_link_libraries(Silvano PRIVATE "${NCURSES_PATH}/wincon/pdcurses.a" winmm)
else()
    if(NOT EXISTS "${NCURSES_PATH}/vt/libpdcurses.a")
        message(FATAL_ERROR ${ERROR_MESSAGE})
    endif()
    target_link_libraries(Silvano PRIVATE "${NCURSES_PATH}/vt/libpdcurses.a")
endif()