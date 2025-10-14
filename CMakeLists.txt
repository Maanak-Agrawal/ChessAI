# Include local CMake config if it exists
if(EXISTS "${CMAKE_SOURCE_DIR}/CMakeLocal.cmake")
    include("${CMAKE_SOURCE_DIR}/CMakeLocal.cmake")
endif()

cmake_minimum_required(VERSION 3.21)
project(scene_opengl)

set(CMAKE_CXX_STANDARD 20)

find_package(glfw3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)

add_executable(scene_opengl
    openglCode/src/vbo.cpp
    openglCode/src/vao.cpp
    openglCode/src/window.cpp
    openglCode/src/shaderProgram.cpp
    openglCode/src/stb.cpp
    openglCode/src/texture.cpp
    src/board.cpp
    src/main.cpp
)


target_include_directories(scene_opengl
    PRIVATE
    openglCode/headers
    headers
)

target_link_libraries(scene_opengl
    PRIVATE
    opengl32
    glfw
    glm::glm
    glad::glad
)
