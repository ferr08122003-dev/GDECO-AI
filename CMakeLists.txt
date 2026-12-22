
cmake_minimum_required(VERSION 3.21)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

project(DecoAI VERSION 0.1.0)

# Detectar automáticamente los archivos C++
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    src/*.cpp
)

# Crear la biblioteca del mod
add_library(${PROJECT_NAME} SHARED ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)
# Localizar el SDK oficial de Geode
if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR
        "Geode SDK not found!"
    )
else()
    message(STATUS "Found Geode SDK: $ENV{GEODE_SDK}")
endif()

# Cargar Geode
add_subdirectory(
    $ENV{GEODE_SDK}
    ${CMAKE_CURRENT_BINARY_DIR}/geode
)

# Configurar la extensión
setup_geode_mod(${PROJECT_NAME})
