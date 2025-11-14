cmake_minimum_required(VERSION 3.22)
project(task3)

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
FetchContent_Declare(
        glm
        GIT_REPOSITORY	https://github.com/g-truc/glm.git
        GIT_TAG 	bf71a834948186f4097caa076cd2663c69a10e1e #refs/tags/1.0.1
)
FetchContent_MakeAvailable(glfw)
FetchContent_MakeAvailable(glm)

add_executable(task3 main.cpp)

include_directories(${GLEW_INCLUDE_DIR})
target_link_libraries(task3 PRIVATE ${GLEW_LIBRARY} OpenGL::GL glfw)
target_link_libraries(task3 PRIVATE glu32)
target_link_libraries(task3 PRIVATE glm::glm)