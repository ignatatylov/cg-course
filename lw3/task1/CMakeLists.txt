cmake_minimum_required(VERSION 3.22)
project(task1)

set(CMAKE_CXX_STANDARD 20)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

add_executable(task1 main.cpp)

target_link_libraries(task1 OpenGL::GL GLUT::GLUT)
