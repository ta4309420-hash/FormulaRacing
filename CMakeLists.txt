cmake_minimum_required(VERSION 3.15)
project(FormulaRacing)

set(CMAKE_CXX_STANDARD 17)

# Скачиваем Raylib прямо во время сборки
include(FetchContent)
FetchContent_Declare(
  raylib
  GIT_REPOSITORY https://github.com/raysan5/raylib.git
  GIT_TAG 5.0
)
FetchContent_MakeAvailable(raylib)

# Наш файл с игрой
add_executable(FormulaRacing src/main.cpp)
target_link_libraries(FormulaRacing PRIVATE raylib)

# Копируем ресурсы (если будут)
# add_custom_command(TARGET FormulaRacing POST_BUILD ...)
