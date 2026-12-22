cmake_minimum_required(VERSION 3.21)
project(DecoAI VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Geode's CLI supplies the SDK/toolchain when building this project.
find_package(Geode REQUIRED)

add_library(${PROJECT_NAME} SHARED
    src/main.cpp
    src/DecoAIConfig.cpp
    src/PromptPlanner.cpp
)

setup_geode_mod(${PROJECT_NAME})
