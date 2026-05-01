cmake_minimum_required(VERSION 3.10)
set(CMAKE_CXX_STANDARD 17)

LINK_DIRECTORIES(
    $ENV{WELTERGEN}
)

add_library(efds_lib
    src/classifier.cpp
	src/weak_classifier.cpp
    src/iis_source.cpp
    src/iis_sink.cpp
    src/efds_graph.cpp
)

target_include_directories(efds_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/training/src
)

target_link_libraries(efds_lib
    training_lib
    welt_c_edges
    welt_c_runtime
    welt_cpp_actors_basic
    welt_cpp_actor
    welt_cpp_actors_image
    welt_cpp_runtime
    welt_cpp_utils
    welt_cpp_graph
)

add_executable(detect
    src/efds_driver.cpp
)

target_link_libraries(detect
    efds_lib
    training_lib
)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9.0)
    target_link_libraries(detect stdc++fs)
endif()

INSTALL(TARGETS detect DESTINATION $ENV{UXTMP})
