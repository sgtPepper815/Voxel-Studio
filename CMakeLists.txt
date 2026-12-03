cmake_minimum_required(VERSION 3.25)

project(VoxelStudio LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

set(Qt6_DIR "C:/Qt/6.11.1/msvc2022_64/lib/cmake/Qt6")

find_package(Qt6 REQUIRED COMPONENTS
    Widgets
    OpenGL
    OpenGLWidgets
)

add_executable(VoxelStudio
    src/main.cpp
     "src/viewport.h" 
     "src/viewport.cpp" 
     "src/orbit_camera.h" 
)

target_link_libraries(VoxelStudio PRIVATE
    Qt6::Widgets
    Qt6::OpenGL
    Qt6::OpenGLWidgets
)

add_subdirectory(external/glm)
target_link_libraries(VoxelStudio PRIVATE glm::glm)