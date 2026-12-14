cmake_minimum_required(VERSION 3.24)
project(Result3D LANGUAGES CXX RC)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_SUPPRESS_DEVELOPER_WARNINGS ON)

# Vulkan comes from the SDK you installed (found via VULKAN_SDK)
find_package(Vulkan REQUIRED)

# GLFW and GLM are downloaded automatically into build/_deps
# We import Jolt (physics) in the same manner when we get there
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

add_subdirectory(engine)
function(result3d_deploy target)
    set(engine_resources "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/resources")
    set(game_resources "${CMAKE_CURRENT_SOURCE_DIR}/resources")          # next to the CALLER
    file(MAKE_DIRECTORY "${game_resources}")
    add_custom_target(${target}_files ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory "${engine_resources}" "$<TARGET_FILE_DIR:${target}>/resources"
        COMMAND ${CMAKE_COMMAND} -E copy_directory "${game_resources}" "$<TARGET_FILE_DIR:${target}>/resources"
        COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_BINARY_DIR}/shaders" "$<TARGET_FILE_DIR:${target}>/shaders"
        VERBATIM)
    add_dependencies(${target}_files shaders)
    add_dependencies(${target} ${target}_files)
endfunction()
if(PROJECT_IS_TOP_LEVEL)
    add_subdirectory(sandbox)
    add_subdirectory(chisel)
endif()