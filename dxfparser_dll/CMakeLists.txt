cmake_minimum_required(VERSION 3.10)
project(dxfparser_dll)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Define source files from libdxfrw that are needed for DXF parsing
set(LIBDXFRW_SOURCES
    ../src/libdxfrw.cpp
    ../src/drw_entities.cpp
    ../src/drw_objects.cpp
    ../src/drw_header.cpp
    ../src/drw_classes.cpp
    ../src/intern/dxfreader.cpp
    ../src/intern/dxfwriter.cpp
    ../src/intern/drw_textcodec.cpp
    ../src/intern/dwgutil.cpp
    ../src/intern/dwgbuffer.cpp
    ../src/intern/rscodec.cpp
    ../src/intern/drw_dbg.cpp
)

# DLL wrapper sources
set(DLL_SOURCES
    CDXFParser.cpp
    wfileDxf.cpp
)

# Combine all sources
set(ALL_SOURCES ${LIBDXFRW_SOURCES} ${DLL_SOURCES})

# Create shared library (DLL on Windows, .so on Linux)
add_library(dxfparser SHARED ${ALL_SOURCES})

# Include directories
target_include_directories(dxfparser PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../src
)

# Platform-specific settings
if(WIN32)
    # Windows DLL export/import definitions
    target_compile_definitions(dxfparser PRIVATE DXFPARSER_EXPORTS)
    set_target_properties(dxfparser PROPERTIES PREFIX "")
elseif(UNIX)
    # Linux shared library
    set_target_properties(dxfparser PROPERTIES 
        SUFFIX ".so"
        POSITION_INDEPENDENT_CODE ON
    )
endif()

# Link required libraries
find_package(Iconv QUIET)
if(Iconv_FOUND)
    target_link_libraries(dxfparser PRIVATE Iconv::Iconv)
else()
    # On some systems iconv is in libc
    message(STATUS "Iconv not found as separate library, assuming it's in libc")
endif()

# Compiler warnings
if(MSVC)
    target_compile_options(dxfparser PRIVATE /W4)
else()
    target_compile_options(dxfparser PRIVATE -Wall -Wextra)
endif()

# Enable testing
enable_testing()

# Add test suite if BUILD_TESTS is enabled
option(BUILD_TESTS "Build test suite" ON)
if(BUILD_TESTS)
    add_subdirectory(tests)
endif()
