# Curve Editor

## Project Description
**OpenGL Project 2: CAP4730 Computer Graphics  
Spring 2025**

An interactive curve display which shows two types of curve smoothing about control points.<br>
This project with OpenGL focuses on subdivision and DeCaseljau algorithms for curves in 3D space.

## Features
### Subdivision
The subdivision recursively uses linear interpolation between the points at for the given level of subdivision.
### BB-Form Curve
The Bernstein-Bézier form of the curve is calculated using Casteljau's algorithm.
### Tangent, Normal, Binormal
I get the tangent, normal and binormal points in _getFrenetFrame_ by calculating:
- tangent by taking the difference of the dot's point and the next point in the loop.
- normal by taking _(-y, x)_ of the tangent (z the same) and normalizing
- binormal by taking the cross product of the tangent and normal, and normalizing it.<br>

I add each of them to the dot's point to get the points used for drawing the axis lines.

## Controls

### Changing Views
The **default view** is orthographic, looking down the Z axis (XY plane shown).<br>
The **double view** shows the default (XY plane) view on the top of the window, and the orthographic view looking down the X axis (YZ plane) on the bottom of the window.
- **Toggle between default and double view**: press `4` key

### Moving points
- **Move point in XY plane**: hold `L mouse button` on the point and drag
- **Move point in XZ plane**: hold `L shift` and hold `L mouse button` on the point and drag
- NOTE: you can only drag points in the default view

### Curve Smoothing
- **Show/increase levels of subdivision**: press `1` key
- **Toggle Bezier Curve**: press `2` key

### Moving Dot
The dot moves along the bezier curve showing its tangent, normal, and orthogonal axes.<br>
- **Toggle Dot**: while bezier curve is active, press `5` key

## Build
The project can be built using [_CMake_](https://cmake.org/cmake/help/book/mastering-cmake/cmake/Help/guide/tutorial/#build-and-test).

## Libraries / External Resources
The project uses the following libraries:
- **GLFW**: Open Source library for OpenGL, OpenGL ES, and Vulkan for creating windows, contexts and surfaces, receiving input and events
- **OpenGL Extension Wrangler Library (GLEW)**: open-source C/C++ extension loading library
- **OpenGL Mathematics (GLM)**: C++ mathematics library for graphics software based on GLSL specs

The project was built upon a minimal starter code base from CAP4730 Computer Graphics course and uses resources from [Learn OpenGL](https://www.opengl-tutorial.org/) for loading shaders. Scripts in the folder `source/OpenGLTutorial` these external scripts.
