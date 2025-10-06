cmake_minimum_required(VERSION 3.16)

project(Minesweeper LANGUAGES CXX)

# Настройки стандарта C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Политика для опции CMake
set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

# Опция сборки тестов
option(BUILD_TESTS "Build unit tests" ON)

# Qt6 Widgets
find_package(Qt6 COMPONENTS Widgets REQUIRED)
find_package(Threads REQUIRED)

# Подключаем doctest
include(FetchContent)
FetchContent_Declare(
  doctest
  GIT_REPOSITORY https://github.com/doctest/doctest.git
  GIT_TAG v2.4.9
)
FetchContent_MakeAvailable(doctest)

# Подпапка src
add_subdirectory(src)

# Тесты
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
