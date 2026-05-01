cmake_minimum_required(VERSION 3.10)
set(CMAKE_CXX_STANDARD 17)

add_library(training_lib
    src/adaboost.cpp
    src/classifier_cascade.cpp
    src/config.cpp
    src/data_selection.cpp
    src/feature_gen.cpp
)

target_include_directories(training_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

if(NOT CMAKE_CROSSCOMPILING)
    add_executable(training_driver
        src/training_driver.cpp
    )

    target_link_libraries(training_driver
        training_lib
    )

    INSTALL(TARGETS training_driver DESTINATION $ENV{UXTMP})
endif()
