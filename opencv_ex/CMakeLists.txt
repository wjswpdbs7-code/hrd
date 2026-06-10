cmake_minimum_required(VERSION 3.16)
project(opencv_ex)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

add_executable(01_hello_world part1/01_hello_world.cpp)
target_link_libraries(01_hello_world PRIVATE ${OpenCV_LIBS})

add_executable(02_basic_op part1/02_basic_op.cpp)
target_link_libraries(02_basic_op PRIVATE ${OpenCV_LIBS})

add_executable(03_mat_op part1/03_mat_op.cpp)
target_link_libraries(03_mat_op PRIVATE ${OpenCV_LIBS})

add_executable(04_input_array part1/04_input_array.cpp)
target_link_libraries(04_input_array PRIVATE ${OpenCV_LIBS})

add_executable(05_matOp2 part1/05_matOp2.cpp)
target_link_libraries(05_matOp2 PRIVATE ${OpenCV_LIBS})

add_executable(06_video part1/06_video.cpp)
target_link_libraries(06_video PRIVATE ${OpenCV_LIBS})