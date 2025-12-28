cmake_minimum_required(VERSION 3.16)
project(Project1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(Project1
    src/main.cpp
    src/mqtt_client.cpp
)

target_include_directories(Project1
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

target_compile_options(Project1 PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

# ---- Mosdquitto via pkg-config ----
find_package(PkgConfig REQUIRED)
pkg_check_modules(MOSQUITTO REQUIRED IMPORTED_TARGET libmosquitto)

target_link_libraries(Project1 PRIVATE PkgConfig::MOSQUITTO pthread)