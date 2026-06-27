cmake_minimum_required(VERSION 3.20)

project(ab_cpp_project VERSION 0.1.0 LANGUAGES CXX)

option(AB_ENABLE_CUDA "Enable the CUDA backend hooks" OFF)
option(AB_ENABLE_METAL "Enable the Metal backend hooks" OFF)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(AB_PLATFORM_APPLE 0)
set(AB_PLATFORM_LINUX 0)
set(AB_PLATFORM_WINDOWS 0)

if(APPLE)
  set(AB_PLATFORM_APPLE 1)
elseif(UNIX)
  set(AB_PLATFORM_LINUX 1)
elseif(WIN32)
  set(AB_PLATFORM_WINDOWS 1)
endif()

add_executable(ab_cpp_project
  src/app.cpp
  src/backend.cpp
  src/main.cpp
  src/backends/cpu_backend.cpp
)

set_target_properties(ab_cpp_project PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

if(CMAKE_CONFIGURATION_TYPES)
  foreach(cfg ${CMAKE_CONFIGURATION_TYPES})
    string(TOUPPER "${cfg}" cfg_upper)
    set_target_properties(ab_cpp_project PROPERTIES
      "RUNTIME_OUTPUT_DIRECTORY_${cfg_upper}" "${CMAKE_BINARY_DIR}/bin/${cfg}"
    )
  endforeach()
endif()

target_include_directories(ab_cpp_project
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_BINARY_DIR}/generated
)

if(MSVC)
  target_compile_options(ab_cpp_project PRIVATE /W4)
else()
  target_compile_options(ab_cpp_project PRIVATE -Wall -Wextra -Wpedantic)
endif()

configure_file(
  ${CMAKE_CURRENT_SOURCE_DIR}/include/ab/config.hpp.in
  ${CMAKE_CURRENT_BINARY_DIR}/generated/ab/config.hpp
  @ONLY
)

if(AB_ENABLE_CUDA)
  target_sources(ab_cpp_project PRIVATE src/backends/cuda_backend.cpp)
endif()

if(AB_ENABLE_METAL)
  target_sources(ab_cpp_project PRIVATE src/backends/metal_backend.cpp)
endif()

find_package(SDL2 CONFIG QUIET)
if(SDL2_FOUND)
  target_compile_definitions(ab_cpp_project PRIVATE AB_HAVE_SDL2=1)
  if(TARGET SDL2::SDL2)
    target_link_libraries(ab_cpp_project PRIVATE SDL2::SDL2)
  endif()
endif()

find_package(SDL2_image CONFIG QUIET)
if(SDL2_image_FOUND)
  target_compile_definitions(ab_cpp_project PRIVATE AB_HAVE_SDL2_IMAGE=1)
  if(TARGET SDL2_image::SDL2_image)
    target_link_libraries(ab_cpp_project PRIVATE SDL2_image::SDL2_image)
  elseif(TARGET SDL2_image::SDL2_image-static)
    target_link_libraries(ab_cpp_project PRIVATE SDL2_image::SDL2_image-static)
  endif()
endif()

find_package(SDL2_ttf CONFIG QUIET)
if(SDL2_ttf_FOUND)
  target_compile_definitions(ab_cpp_project PRIVATE AB_HAVE_SDL2_TTF=1)
  if(TARGET SDL2_ttf::SDL2_ttf)
    target_link_libraries(ab_cpp_project PRIVATE SDL2_ttf::SDL2_ttf)
  elseif(TARGET SDL2_ttf::SDL2_ttf-static)
    target_link_libraries(ab_cpp_project PRIVATE SDL2_ttf::SDL2_ttf-static)
  endif()
endif()

if(WIN32)
  find_package(directxmath CONFIG QUIET)
  if(directxmath_FOUND)
    target_compile_definitions(ab_cpp_project PRIVATE AB_HAVE_DIRECTXMATH=1)
  endif()
endif()

if(UNIX AND NOT APPLE)
  find_package(X11 QUIET)
  if(X11_FOUND)
    target_compile_definitions(ab_cpp_project PRIVATE AB_HAVE_X11=1)
  endif()
endif()

include(GNUInstallDirs)
install(TARGETS ab_cpp_project RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
