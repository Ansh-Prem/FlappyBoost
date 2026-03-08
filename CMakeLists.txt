cmake_minimum_required(VERSION 3.16)
project(FlappyBoost LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# SFML
find_package(SFML 2.5 COMPONENTS graphics window system audio REQUIRED)

# Boost (Asio + program_options + property_tree)
find_package(Boost REQUIRED COMPONENTS program_options)

add_executable(FlappyBoost
  src/main.cpp
  src/core/Application.cpp
  src/core/GameLoop.cpp
  src/core/StateStack.cpp
  src/game/Bird.cpp
  src/game/Pipes.cpp
  src/game/PlayState.cpp
  src/game/MenuState.cpp
  src/game/GameOverState.cpp
  src/net/LeaderboardClient.cpp
  src/util/Config.cpp
)

target_include_directories(FlappyBoost PRIVATE include)
target_link_libraries(FlappyBoost PRIVATE sfml-graphics sfml-window sfml-system sfml-audio Boost::program_options)