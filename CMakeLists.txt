cmake_minimum_required(VERSION 3.22)
project(ricochet LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(${PROJECT_NAME} main.cpp cursor.cpp particle.cpp spatialgrid.cpp)

# Point to the precompiled include and lib folders inside libs/raylib
target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/libs/raylib/include")
target_link_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/libs/raylib/lib")

# Link raylib and required Windows MinGW system libraries
target_link_libraries(${PROJECT_NAME} PRIVATE raylib opengl32 gdi32 winmm)
