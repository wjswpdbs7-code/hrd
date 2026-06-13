cmake_minimum_required(VERSION 3.16)
project(opencv_cpp_part6)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

file(GLOB SOURCES "*.cpp")

foreach(SOURCE ${SOURCES})
    file(READ ${SOURCE} SOURCE_CONTENTS)
    if(SOURCE_CONTENTS STREQUAL "")
        message(STATUS "Skipping empty source file: ${SOURCE}")
        continue()
    endif()

    get_filename_component(EXE_NAME ${SOURCE} NAME_WE)
    add_executable(${EXE_NAME} ${SOURCE})
    target_link_libraries(${EXE_NAME} ${OpenCV_LIBS})
endforeach()