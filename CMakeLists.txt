cmake_minimum_required(VERSION 3.1.0)

project(lsr VERSION 1.0)

set(CMAKE_SHARED_LIBRARY_PREFIX "")
set(CMAKE_BINARY_DIR ${CMAKE_SOURCE_DIR}/bin)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

add_compile_options(
  -std=c++2a
  -fopenmp
  -Ofast
  -Wall
  -Wno-sign-compare
)
# -fopenmp required for both compile and link
add_link_options(
  -Ofast
  -fopenmp
)
include_directories(
  "include"
  "ext"
)


### Compile core framework components
add_library(lsr_core OBJECT
  src/core/scene.cpp
  src/core/module.cpp
  src/core/spectrum.cpp
  src/core/fs.cpp
  src/core/bvh.cpp
)


### Link core
add_library(lsr SHARED)
target_link_libraries(lsr PUBLIC lsr_core)


### Link external libraries

## tinyexr
add_library(exr SHARED ext/tinyexr/tinyexr.cpp ext/tinyexr/miniz.c)
target_compile_options(exr PRIVATE
  -Wno-unused-function
  -Wno-unused-but-set-variable
)
target_link_libraries(lsr PUBLIC exr)

## pugixml
add_library(xml SHARED ext/pugixml/pugixml.cpp)
target_link_libraries(lsr PUBLIC xml)

## tinyobj
# tinyobj is a header only file, thus not compiled independently


### Create executable
add_executable(bin src/core/lsr.cpp)
target_link_libraries(bin PRIVATE lsr)
set_target_properties(bin PROPERTIES OUTPUT_NAME lsr)


### Compile modules
function(add_module MODULE TARGET)
  add_library(${TARGET} SHARED src/${MODULE}/${TARGET}.cpp)
  target_link_libraries(${TARGET} PRIVATE lsr)
  set_target_properties(${TARGET} PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY module
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/module
  )
endfunction(add_module)

## bsdfs
add_module(bsdf phong)
add_module(bsdf dielectric)

## cameras
add_module(camera perspective)

## emitters
add_module(emitter area)

## films
add_module(film hdr)

## filters
add_module(filter box)
add_module(filter gaussian)

## integrators
add_module(integrator path)

## samplers
add_module(sampler independent)
add_module(sampler lowdiscrep)

## shapes
add_module(shape obj)

## textures
add_module(texture bitmap)