cmake_minimum_required (VERSION 3.5)
project (CurveEditor)


# set C++17 standard
set(CMAKE_CXX_STANDARD 17)


# find OpenGL dependecies
find_package(OpenGL REQUIRED)


# prevent build inside root directory
if( CMAKE_BINARY_DIR STREQUAL CMAKE_SOURCE_DIR )
    message( FATAL_ERROR "Build directory is same as root! Select a subdirectory \root instead" )
endif()


# warnings for spaces in directory names
if( CMAKE_SOURCE_DIR MATCHES " " )
	message( "WARNING: the source directory contains spaces. May result in compile issues." )
endif()
if( CMAKE_BINARY_DIR MATCHES " " )
	message( "WARNING: the source directory contains spaces. May result in compile issues." )
endif()


# Compile external dependencies 
add_subdirectory(external)


# Enable use of legacy CMake include_directories (global)
cmake_policy(SET CMP0026 OLD)

# create variable ALL_LIBS containing all the library dependencies
set(ALL_LIBS
	${OPENGL_LIBRARY}
	glfw
	GLEW_1130
)

# add compile time macros for static linking and other stuff
add_definitions(
	-DTW_STATIC
	-DTW_NO_LIB_PRAGMA
	-DGLEW_STATIC
	-DTW_NO_DIRECT3D
	-D_CRT_SECURE_NO_WARNINGS
)


add_executable(curve-editor
	source/main.cpp
	source/PointsObject.cpp
	source/PointsObject.hpp

	source/OpenGLTutorial/shader.cpp
	source/OpenGLTutorial/shader.hpp
	
	source/shaders/lineVertexShader.glsl
	source/shaders/lineFragmentShader.glsl
	source/shaders/OneColorVertexShader.glsl
	source/shaders/OneColorFragmentShader.glsl
	source/shaders/pointVertexShader.glsl
	source/shaders/pointFragmentShader.glsl
	source/shaders/pickingPointVertexShader.glsl
	source/shaders/pickingPointFragmentShader.glsl
)


# include directories to compiler header search path
include_directories(
	external/glfw-3.1.2/include/
	external/glm-0.9.7.1/
	external/glew-1.13.0/include/
	external/assimp-3.0.1270/include/
	.
)


# link the executable to the libraries
target_link_libraries(curve-editor PRIVATE ${ALL_LIBS})


# create Visual Studio / XCode filter groups
SOURCE_GROUP(shaders REGULAR_EXPRESSION ".*/shaders/.*" )
SOURCE_GROUP(OpenGLTutorialResources REGULAR_EXPRESSION ".*/OpenGLTutorial/.*" )


# move executable to the source directory if not in XCode
if (NOT ${CMAKE_GENERATOR} MATCHES "Xcode" )
	add_custom_command(
   		TARGET curve-editor POST_BUILD
   		COMMAND ${CMAKE_COMMAND} -E copy
		"${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_CFG_INTDIR}/curve-editor${CMAKE_EXECUTABLE_SUFFIX}"
		"${CMAKE_CURRENT_SOURCE_DIR}/source/"
	)
endif ()