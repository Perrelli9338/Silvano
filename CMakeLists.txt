cmake_minimum_required(VERSION 3.11)
project(Silvano C)

set(NCURSES_PATH "${CMAKE_CURRENT_SOURCE_DIR}/lib/PDCursesMod")
set(PDC_SDL2_BUILD OFF CACHE BOOL "" FORCE)
set(PDC_SDL2_DEPS_BUILD OFF CACHE BOOL "" FORCE)
set(PDC_GL_BUILD OFF CACHE BOOL "" FORCE)

add_subdirectory("${NCURSES_PATH}" EXCLUDE_FROM_ALL)

add_library(Silvano STATIC
        src/components.c
        src/utils/window.c
        src/utils/input.c
        src/utils/panic.c
)
target_include_directories(Silvano PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_include_directories(Silvano PRIVATE "${NCURSES_PATH}")

if(WIN32 OR MINGW OR MSYS)
    target_link_libraries(Silvano PUBLIC vt_pdcurses winmm)
else()
    target_link_libraries(Silvano PUBLIC vt_pdcurses)
endif()