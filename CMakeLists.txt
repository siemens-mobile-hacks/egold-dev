cmake_minimum_required(VERSION 3.20)
set(CMAKE_TOOLCHAIN_FILE "${CMAKE_CURRENT_LIST_DIR}/lib/toolchain.cmake")
project(egold LANGUAGES C ASM)
include(lib/egold.cmake)

add_subdirectory(unit)
add_subdirectory(examples)
