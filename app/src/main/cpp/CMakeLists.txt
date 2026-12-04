cmake_minimum_required(VERSION 3.22.1)

project(SensibleGamesEngine LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(GLUE_DIR
    ${ANDROID_NDK}/sources/android/native_app_glue
)

add_library(native_app_glue STATIC
    ${GLUE_DIR}/android_native_app_glue.c
)

target_include_directories(native_app_glue PUBLIC
    ${GLUE_DIR}
)

add_library(sge SHARED
    main.cpp
    core/Engine.cpp
    graphics/Renderer.cpp
    world/World.cpp
)

target_include_directories(sge PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${GLUE_DIR}
)

find_library(ANDROID_LIB android)
find_library(LOG_LIB log)
find_library(EGL_LIB EGL)
find_library(GLES_LIB GLESv2)

target_link_libraries(sge
    native_app_glue
    ${ANDROID_LIB}
    ${LOG_LIB}
    ${EGL_LIB}
    ${GLES_LIB}
)
