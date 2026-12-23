cmake_minimum_required(VERSION 4.4.3)
project(tiny_physic_engine VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)

add_executable(tiny_physic_engine
    src/main.cpp
    src/config.h
    src/glad.c
    src/shader.h
    src/circular.h
    src/shader.frag
    src/shader.vert
    src/physic.h
    src/rectangular.h
)

target_include_directories(tiny_physic_engine PRIVATE dependencies)
target_link_libraries(tiny_physic_engine glfw3 OpenGL::GL)