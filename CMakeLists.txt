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
	src/mesh.cpp
	src/geometry.cpp
	src/camera.cpp
	src/text.cpp
	src/block.cpp
	src/chunk.cpp
	src/world.cpp
)

target_link_libraries(notcraft
	PRIVATE
	OpenGL::GL
	GLEW::GLEW
	glfw
	noise
)

