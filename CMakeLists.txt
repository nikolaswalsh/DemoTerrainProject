# CMakeList.txt : Top-level CMake project file, do global configuration
# and include sub-projects here.
#
cmake_minimum_required (VERSION 3.21)
project(DemoTerrainProject CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_path(STB_INCLUDE_DIRS "stb_image.h")

file(GLOB SOURCES src/*.cpp)
add_executable(DemoTerrainProject ${SOURCES} "src/loadShader.cpp")
target_include_directories(DemoTerrainProject PRIVATE ${STB_INCLUDE_DIRS})
target_link_libraries(DemoTerrainProject PRIVATE glfw glad::glad glm::glm)

add_custom_command(TARGET DemoTerrainProject POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/shaders $<TARGET_FILE_DIR:DemoTerrainProject>/shaders
  COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:DemoTerrainProject>/assets)
