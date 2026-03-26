cmake_minimum_required(VERSION 3.10)
project(notcraft)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

add_executable(notcraft
       	src/main.cpp
	src/engine/graphics/mesh.cpp
	src/utils/geometry.cpp
	src/engine/camera.cpp
	src/engine/graphics/text/text.cpp
	src/voxel/block/block.cpp
	src/voxel/chunk/chunk.cpp
	src/voxel/generation/world.cpp
)

target_include_directories(notcraft PRIVATE src)
target_link_libraries(notcraft
	PRIVATE
	OpenGL::GL
	GLEW::GLEW
	glfw
	noise
)


