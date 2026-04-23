cmake_minimum_required(VERSION 3.10)

# UPDATE WHEN FINSIHED

add_library(efds_lib
    src/efds_graph.cpp
    src/weak_classifier.cpp
)

target_include_directories(efds_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${PROJECT_SOURCE_DIR}/training/src
)

target_link_libraries(efds_lib
    training_lib
)
