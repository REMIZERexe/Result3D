cmake_minimum_required(VERSION 3.24)
project(Result3D LANGUAGES CXX RC)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Vulkan comes from the SDK you installed (found via VULKAN_SDK)
find_package(Vulkan REQUIRED)

# GLFW and GLM are downloaded automatically into build/_deps
include(FetchContent)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
    GIT_SHALLOW TRUE)

FetchContent_Declare(glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.1
    GIT_SHALLOW TRUE)

FetchContent_Declare(stb
    GIT_REPOSITORY https://github.com/nothings/stb.git
    GIT_TAG master
    GIT_SHALLOW TRUE)

FetchContent_Declare(tinyobjloader
    GIT_REPOSITORY https://github.com/tinyobjloader/tinyobjloader.git
    GIT_TAG v2.0.0rc13
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(glfw glm stb tinyobjloader)

file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.cpp")
add_executable(engine ${ENGINE_SOURCES})

target_sources(engine PRIVATE
    src/resources/app.rc
)

target_precompile_headers(engine PRIVATE ${CMAKE_SOURCE_DIR}/src/Common.h)

target_compile_definitions(engine PRIVATE
    VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
    VULKAN_HPP_HANDLE_ERROR_OUT_OF_DATE_AS_SUCCESS
    SHADER_DIR="${CMAKE_SOURCE_DIR}/src/shaders"
    PROJECT_SRC_DIR="${CMAKE_SOURCE_DIR}/src")

target_link_libraries(engine PRIVATE
    Vulkan::Vulkan
    glfw
    glm::glm
    tinyobjloader
)
target_include_directories(engine PRIVATE ${CMAKE_SOURCE_DIR}/src ${stb_SOURCE_DIR})

# ---- Slang shader compilation ----
set(SHADERS_DIR "${CMAKE_SOURCE_DIR}/src/shaders")

# Find slangc in the Vulkan SDK (or anywhere on PATH)
find_program(SLANGC_EXECUTABLE slangc
    HINTS "$ENV{VULKAN_SDK}/Bin"
    REQUIRED)

# Every .slang file in src/shaders is compiled together
file(GLOB SHADER_SLANG_SOURCES CONFIGURE_DEPENDS "${SHADERS_DIR}/*.slang")

add_custom_command(
    OUTPUT "${SHADERS_DIR}/slang.spv"
    COMMAND ${SLANGC_EXECUTABLE} ${SHADER_SLANG_SOURCES}
            -target spirv -profile spirv_1_4 -emit-spirv-directly
            -fvk-use-entrypoint-name
            -entry vertMain -entry fragMain
            -o "${SHADERS_DIR}/slang.spv"
    DEPENDS ${SHADER_SLANG_SOURCES}
    COMMENT "Compiling Slang shaders"
    VERBATIM)

# Make so Windows names my app correctly
set_target_properties(engine PROPERTIES
    OUTPUT_NAME "Result3D"
)

# ALL = built every time you build; add_dependencies = built before the engine
add_custom_target(shaders ALL DEPENDS "${SHADERS_DIR}/slang.spv")
add_dependencies(engine shaders)