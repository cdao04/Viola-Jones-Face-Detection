CMAKE_MINIMUM_REQUIRED(VERSION 3.10)

PROJECT(team6)

set(CMAKE_CXX_STANDARD 14)

add_subdirectory(src)

# add other directories later (if needed)



if(EXISTS "${PROJECT_SOURCE_DIR}/test")
	add_subdirectory(test)
endif()
