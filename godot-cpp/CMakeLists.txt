cmake_minimum_required(VERSION 4.5)

# Silence unused variable warning when specified from toolchain
if(CMAKE_C_COMPILER)
endif()

set(LIBNAME "template") # "The name of the library"

# Now we can specify our own project which will inherit any global cmake properties or variables that have been defined.
project(${LIBNAME}
    VERSION 1.0
    # DESCRIPTION "This repository serves as a quickstart template for GDExtension development with Godot 4.0+."
    # HOMEPAGE_URL "https://github.com/enetheru/godot-cpp-template/tree/main"
    LANGUAGES CXX
)

add_library(${LIBNAME} SHARED)

# load vendor library
include(${PROJECT_SOURCE_DIR}/cmake/module.cmake)

file(GLOB_RECURSE MODULE_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cppm")
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

target_sources(${LIBNAME}
    PUBLIC
    FILE_SET CXX_MODULES
    FILES ${MODULE_SOURCES} ${VENDOR_MODULE_FILE}
    PRIVATE
        ${SOURCES}
)


target_link_libraries(${LIBNAME} PRIVATE godot-cpp)

# Require at least C++17 for this target
set_property(TARGET ${LIBNAME} PROPERTY CXX_STANDARD 26)
