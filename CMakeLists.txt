cmake_minimum_required(VERSION 3.25)

project(VoxelStudio LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

include(FetchContent)

# Qt is located via CMAKE_PREFIX_PATH (see CMakePresets.json / QT_ROOT)
find_package(Qt6 REQUIRED COMPONENTS
    Widgets
    OpenGL
    OpenGLWidgets
)

add_executable(VoxelStudio
    src/main.cpp
     src/viewport.h
     src/viewport.cpp
     src/orbit_camera.h 
     src/voxel_grid.h
     src/voxel_grid.cpp
     src/voxel_generator.h
     src/voxel_generator.cpp
     src/main_window.h
     src/main_window.cpp
     src/scene.h
     src/scene.cpp
)

target_link_libraries(VoxelStudio PRIVATE
    Qt6::Widgets
    Qt6::OpenGL
    Qt6::OpenGLWidgets
)

# GLM
FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 6f14f4792a0cde5d0cf2c910506724d61cb95834
)

FetchContent_MakeAvailable(glm)
target_link_libraries(VoxelStudio PRIVATE glm::glm)

# Google Test

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.17.0
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

# Unit tests
enable_testing()

add_library(VoxelCore STATIC
    src/voxel_grid.h
    src/voxel_grid.cpp
)

target_include_directories(VoxelCore PUBLIC src)

add_executable(VoxelStudioTests
    tests/voxel_grid_test.cpp
)

target_link_libraries(VoxelStudioTests PRIVATE
    VoxelCore
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(VoxelStudioTests)