set(CMAKE_TOOLCHAIN_FILE "C:/Users/maana/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "Vcpkg toolchain file")
set(VCPKG_TARGET_TRIPLET "x64-windows-static" CACHE STRING "Vcpkg target triplet")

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
    # src/main.cpp
    src/aiMain.cpp
    src/ai.cpp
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
