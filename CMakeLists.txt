cmake_minimum_required(VERSION 3.20)

### Common
if(CMAKE_SIZEOF_VOID_P EQUAL 4)
    set(TARGET_BITS "32")
else()
    set(TARGET_BITS "64")
endif()
if(WIN32)
    set(TARGET_OS "windows")
elseif(UNIX)
    set(TARGET_OS "linux")
endif()

if(NOT(CMAKE_BUILD_TYPE))
    set(CMAKE_BUILD_TYPE Release)
endif()

### Project
project(pd2_mod_doc VERSION 1.0)
list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)

file(GLOB_RECURSE SOURCES src/*.cpp src/*.h src/*.hpp)
add_executable(${PROJECT_NAME} ${SOURCES})

set_target_properties(${PROJECT_NAME} PROPERTIES
        CXX_STANDARD 23
        CXX_STANDARD_REQUIRED ON
)
target_include_directories(${PROJECT_NAME} PRIVATE src)
