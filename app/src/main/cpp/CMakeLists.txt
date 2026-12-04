cmake_minimum_required(VERSION 3.22.1)

project("sensiblegamesengine")

# This is the library that will become libSGE.so
add_library(
        sge
        SHARED
        core/Engine.cpp
)

# So #include "core/Engine.h" works
target_include_directories(
        sge PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
)

find_library(
        log-lib
        log
)

target_link_libraries(
        sge
        ${log-lib}
        android
)
