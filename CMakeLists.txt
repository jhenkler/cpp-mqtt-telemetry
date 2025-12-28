cmake_minimum_required(VERSION 3.16)
project(cpp-mqtt-telemetry LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(cpp-mqtt-telemetry
    src/main.cpp
    src/mqtt_client.cpp
)

target_include_directories(cpp-mqtt-telemetry
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

target_compile_options(cpp-mqtt-telemetry PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

# ---- Mosdquitto via pkg-config ----
find_package(PkgConfig REQUIRED)
pkg_check_modules(MOSQUITTO REQUIRED IMPORTED_TARGET libmosquitto)

target_link_libraries(cpp-mqtt-telemetry PRIVATE PkgConfig::MOSQUITTO pthread)