cmake_minimum_required(VERSION 3.20)
project(rgz_cube)

set(CMAKE_CXX_STANDARD 20)

include_directories(${CMAKE_SOURCE_DIR}/freeglut-MinGW/include)
link_directories(${CMAKE_SOURCE_DIR}/freeglut-MinGW/lib)

find_package(OpenGL REQUIRED)

# Указываем исходные файлы для сборки
add_executable(rgz_cube main.cpp
        Program.cpp
        Program.cpp)

target_link_libraries(rgz_cube OpenGL::GL glu32 freeglut)