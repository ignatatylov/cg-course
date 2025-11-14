cmake_minimum_required(VERSION 3.22)
project(task2)

set(CMAKE_CXX_STANDARD 20)

# Пути к GLEW (замените путь на ваш)
set(GLEW_INCLUDE_DIR "D:/programs/C++/cg-course/glew-2.1.0/include")
set(GLEW_LIBRARY "D:/programs/C++/cg-course/glew-2.1.0/lib/Release/x64/glew32.lib")

# Подключаем OpenGL
find_package(OpenGL REQUIRED)

# Подключаем GLFW
include(FetchContent)
FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG latest
)
FetchContent_MakeAvailable(glfw)

# Создаем исполняемый файл
add_executable(task2 main.cpp)

# Указываем GLEW и OpenGL
include_directories(${GLEW_INCLUDE_DIR})
target_link_libraries(task2 PRIVATE ${GLEW_LIBRARY} OpenGL::GL glfw)
