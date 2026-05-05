cmake_minimum_required(VERSION 3.10)
PROJECT(team6-project)

if(CMAKE_CROSSCOMPILING)
    set(CMAKE_CXX_STANDARD 14)
else()
    set(CMAKE_CXX_STANDARD 17)
endif()
set(CMAKE_CXX_STANDARD_REQUIRED ON)

INCLUDE_DIRECTORIES(
    $ENV{UXWELTER}/lang/cpp/src/gems/actors/common
    $ENV{UXWELTER}/lang/cpp/src/gems/actors/basic
    $ENV{UXWELTER}/lang/cpp/src/tools/graph
    $ENV{UXWELTER}/lang/c/src/tools/runtime
    $ENV{UXWELTER}/lang/c/src/gems/actors/common
    $ENV{UXWELTER}/lang/c/src/gems/edges
)

add_subdirectory(efds)
add_subdirectory(training)
