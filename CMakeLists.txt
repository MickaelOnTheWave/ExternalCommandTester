cmake_minimum_required (VERSION 3.2)

project(ExternalCommandTester)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(libs)

file(GLOB SOURCES "src/*")

add_executable(ExternalCommandTester ${SOURCES})
target_link_libraries (ExternalCommandTester BasicToolsLib)


