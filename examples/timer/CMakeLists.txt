cmake_minimum_required(VERSION 3.11)
project(Silvano-example-timer C)

add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../.." Silvano)

add_executable(Silvano-example-timer timer.c)
target_link_libraries(Silvano-example-timer PRIVATE Silvano)
