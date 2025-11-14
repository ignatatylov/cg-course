cmake_minimum_required(VERSION 3.22)
project(task1)

set(CMAKE_CXX_STANDARD 20)

set(GLEW_INCLUDE_DIR "D:/programs/C++/cg-course/glew-2.1.0/include")
set(GLEW_LIBRARY "D:/programs/C++/cg-course/glew-2.1.0/lib/Release/x64/glew32.lib")

find_package(OpenGL REQUIRED)

include(FetchContent)
FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG latest
)
FetchContent_MakeAvailable(glfw)

add_executable(task1 main.cpp)

include_directories(${GLEW_INCLUDE_DIR})
target_link_libraries(task1 PRIVATE ${GLEW_LIBRARY} OpenGL::GL glfw)
target_link_libraries(task1 PRIVATE glu32)


