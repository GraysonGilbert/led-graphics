cmake_minimum_required(VERSION 3.22)
project(led_graphics LANGUAGES CXX)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
endif()

add_library(gfx_core STATIC
    src/canvas.cpp
)
add_library(gfx::core ALIAS gfx_core)

target_compile_features(gfx_core PUBLIC cxx_std_20)

target_include_directories(gfx_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    target_compile_options(gfx_core PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Werror
        -fno-exceptions
        -fno-rtti
    )
endif()