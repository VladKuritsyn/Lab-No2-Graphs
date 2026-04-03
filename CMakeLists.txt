cmake_minimum_required(VERSION 3.10)
project(LabGraphs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(WIN32)
    add_compile_options(-static-libgcc -static-libstdc++)
endif()

# === Тесты (Catch2) ===
include(FetchContent)
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        v3.5.0
)
FetchContent_MakeAvailable(Catch2)

# ВАЖНО: Список файлов для тестов
set(TEST_SOURCES
    src/Graph.cpp
    src/GraphGenerator.cpp
    src/parsers/EdgeListParser.cpp
    src/parsers/MatrixParser.cpp
    src/parsers/DimacsParser.cpp
    src/Serializer.cpp 
    tests/test_main.cpp
)

# Отладочный вывод - покажет, какие файлы видит CMake
message(STATUS "Test sources: ${TEST_SOURCES}")

add_executable(tests ${TEST_SOURCES})
target_include_directories(tests PRIVATE include)
target_link_libraries(tests PRIVATE Catch2::Catch2WithMain)

# === Основной исполняемый файл ===
set(LAB_SOURCES
    src/Graph.cpp
    src/GraphGenerator.cpp
    src/parsers/EdgeListParser.cpp
    src/parsers/MatrixParser.cpp
    src/parsers/DimacsParser.cpp
    src/Serializer.cpp 
    src/main.cpp
)

add_executable(lab ${LAB_SOURCES})
target_include_directories(lab PRIVATE include)