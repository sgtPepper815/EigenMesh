cmake_minimum_required(VERSION 3.25)

project(EigenMesh LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

set(Qt6_DIR "C:/Qt/6.11.1/msvc2022_64/lib/cmake/Qt6")

find_package(Qt6 REQUIRED COMPONENTS
    Widgets
    OpenGL
    OpenGLWidgets
)

add_executable(EigenMesh
     src/main.cpp
     "src/viewport.h"
     "src/viewport.cpp"
     "src/main_window.h"
     "src/main_window.cpp"
     "src/geometry/mesh.h"
     "src/geometry/mesh.cpp"
     "src/geometry/mesh_creator.h"
     "src/geometry/mesh_creator.cpp"
     "src/spectral/mesh_operators.h"
     "src/spectral/mesh_operators.cpp"
 "src/geometry/mesh_processing.h" "src/geometry/mesh_processing.cpp")

target_link_libraries(EigenMesh PRIVATE
    Qt6::Widgets
    Qt6::OpenGL
    Qt6::OpenGLWidgets
)

add_custom_command(
    TARGET EigenMesh POST_BUILD

    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/resources"
        "$<TARGET_FILE_DIR:EigenMesh>/resources"

    COMMENT "Copying EigenMesh resources"
)

add_subdirectory(external/eigen)
target_link_libraries(EigenMesh PRIVATE eigen)

if(MSVC)
    target_compile_options(EigenMesh PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(EigenMesh PRIVATE -Wall -Wextra -Wpedantic)
endif()
