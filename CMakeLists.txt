cmake_minimum_required(VERSION 3.16)
project(RuinsOfEldren LANGUAGES CXX)

find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glfw3 REQUIRED)

add_library(ruins_game STATIC
    src/Atmosphere.cpp
    src/Actors.cpp
    src/Camera.cpp
    src/Gameplay.cpp
    src/SpriteAtlas.cpp
    src/Hud.cpp
    src/Player.cpp
    src/Scene.cpp
    src/Sky.cpp
    src/Texture.cpp
    src/Weapon.cpp
    src/World.cpp
)
target_compile_features(ruins_game PUBLIC cxx_std_17)
target_compile_options(ruins_game PRIVATE -Wall -Wextra -Wpedantic)
target_include_directories(ruins_game PUBLIC include)
target_include_directories(ruins_game SYSTEM PUBLIC third_party)
target_compile_definitions(ruins_game PUBLIC
    RUINS_ASSET_DIRECTORY="${CMAKE_CURRENT_SOURCE_DIR}/assets"
)
target_link_libraries(ruins_game PUBLIC
    OpenGL::GL OpenGL::GLU GLEW::GLEW
)

add_executable(ruins_of_eldren src/main.cpp src/Application.cpp src/GameHooks.cpp)
target_link_libraries(ruins_of_eldren PRIVATE ruins_game glfw)
target_compile_options(ruins_of_eldren PRIVATE -Wall -Wextra -Wpedantic)

include(CTest)
if(BUILD_TESTING)
    add_executable(gameplay_tests tests/gameplay.cpp)
    target_link_libraries(gameplay_tests PRIVATE ruins_game)
    add_test(NAME gameplay COMMAND gameplay_tests)

    add_executable(player_death_tests tests/player_death.cpp)
    target_link_libraries(player_death_tests PRIVATE ruins_game)
    add_test(NAME player_death COMMAND player_death_tests)

    if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        add_executable(hooks_tests tests/hooks.cpp src/GameHooks.cpp)
        target_link_libraries(hooks_tests PRIVATE ruins_game)
        add_test(NAME weak_hooks COMMAND hooks_tests)
    endif()
endif()
