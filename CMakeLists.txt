cmake_minimum_required(VERSION 3.16)

project(RuinsOfEldren LANGUAGES CXX)

find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glfw3 REQUIRED)

add_executable(ruins_of_eldren
    src/Application.cpp
    src/Hud.cpp
    src/Player.cpp
    src/Scene.cpp
    src/main.cpp
)

target_compile_features(ruins_of_eldren PRIVATE cxx_std_17)
target_compile_options(ruins_of_eldren PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
target_include_directories(ruins_of_eldren PRIVATE include)
target_include_directories(ruins_of_eldren SYSTEM PRIVATE third_party)
target_compile_definitions(ruins_of_eldren PRIVATE
    RUINS_ASSET_DIRECTORY="${CMAKE_CURRENT_SOURCE_DIR}/assets"
)
target_link_libraries(ruins_of_eldren PRIVATE
    OpenGL::GL
    OpenGL::GLU
    GLEW::GLEW
    glfw
)
