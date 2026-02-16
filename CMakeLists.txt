cmake_minimum_required(VERSION 3.10)
project(Figures)

set(CMAKE_CXX_STANDARD 17)

find_package(GTest REQUIRED)
include_directories(${GTEST_INCLUDE_DIRS})

add_executable(Figures 
    main.cpp 
    Figure.cpp 
    Pentagon.cpp 
    Hexagon.cpp 
    Octagon.cpp
)

add_executable(tests 
    test.cpp 
    Figure.cpp 
    Pentagon.cpp 
    Hexagon.cpp 
    Octagon.cpp
)
target_link_libraries(tests ${GTEST_LIBRARIES} pthread)
