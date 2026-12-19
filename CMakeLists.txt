cmake_minimum_required(VERSION ${CMAKE_VERSION})

set(CMAKE_C_COMPILER x86_64-w64-mingw32-gcc)
set(CMAKE_BUILD_TOOL Makefile)

project(dust-os)

add_subdirectory(bootldr)
