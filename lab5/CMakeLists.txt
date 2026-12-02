cmake_minimum_required(VERSION 3.18)

project(MandelbrotThreads LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

if(MSVC)
    add_compile_options(/utf-8)
    set(CMAKE_CXX_FLAGS_RELEASE "/O2 /DNDEBUG")
else()
    set(CMAKE_CXX_FLAGS_RELEASE "-O3")
endif()

add_executable(mandelbrotThread
    src/main.cpp
    src/mandelbrotSerial.cpp
    src/mandelbrotThread.cpp
    src/ppm.cpp
)