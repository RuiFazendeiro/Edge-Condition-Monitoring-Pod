cmake_minimum_required(VERSION 3.20)
project(EdgeConditionPod C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Includes Globais
include_directories(
    App/Inc
    App/Drivers/Inc
    Core/Inc
)

# Ficheiros Fonte da Aplicação
set(APP_SOURCES
    App/Src/task_sensor.c
    App/Src/task_storage.c
    App/Src/can_protocol.c
    App/Src/edge_analytics.c
    App/Src/app_freertos.c
    App/Drivers/Src/mpu6050.c
    App/Drivers/Src/bme280.c
)

# Executável de Testes Unitários Nativos (Linux/Codespaces)
add_executable(unit_tests Tests/main_test.c ${APP_SOURCES})
target_link_libraries(unit_tests m)