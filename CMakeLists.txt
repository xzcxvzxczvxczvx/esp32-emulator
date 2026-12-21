cmake_minimum_required(VERSION 3.15)

if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE "C:/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE FILEPATH "" FORCE)
endif()

project(esp32_emulator)

set(PahoMqttCpp_DIR "C:/vcpkg/packages/paho-mqttpp3_x64-windows/share/pahomqttcpp")
set(PahoMqttC_DIR  "C:/vcpkg/packages/paho-mqtt_x64-windows/share/eclipse-paho-mqtt-c")




set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# SDL3 location
list(APPEND CMAKE_PREFIX_PATH "C:/SDL3/SDL3-devel-3.4.2-VC/SDL3-3.4.2")
set(SDL3_DIR "C:/SDL3/SDL3-devel-3.4.2-VC/SDL3-3.4.2/cmake" CACHE PATH "" FORCE)

# Find SDL3
find_package(SDL3 REQUIRED CONFIG)


# Add main executable
add_executable(esp32_emulator
    src/main.cpp
    src/display_simulator.cpp
    mocks/Adafruit_GFX_impl.cpp
    mocks/Fonts/FreeMono9pt7b.cpp
    mocks/esp32_globals_shim.cpp
    user_project/user_pages.cpp
    user_project/platform_interface.cpp
)

# Include directories
target_include_directories(esp32_emulator PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/mocks
    ${CMAKE_CURRENT_SOURCE_DIR}/user_project
    ${CMAKE_CURRENT_SOURCE_DIR}/extern
    ${SDL3_INCLUDE_DIRS}
)

# Link SDL3 and paho-mqttpp3
target_link_directories(esp32_emulator PRIVATE "C:/vcpkg/installed/x64-windows/lib")
target_link_libraries(esp32_emulator
    SDL3::SDL3
    paho-mqttpp3
    paho-mqtt3a
)


# SDL3 libraries
target_link_directories(esp32_emulator PRIVATE "${SDL3_DIR}/lib/x64")
