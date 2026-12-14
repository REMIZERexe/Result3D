# Find all the engine's .cpp files and build them into a library
file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
add_library(engine STATIC ${ENGINE_SOURCES} "src/scene/Camera.cpp")

target_compile_features(engine PUBLIC cxx_std_20)
set_target_properties(engine PROPERTIES CXX_EXTENSIONS OFF)

# Compile Common.h once and reuse it, for faster builds
target_precompile_headers(engine PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/Common.h)

# Same as writing #define in the code
target_compile_definitions(engine PUBLIC
    VULKAN_HPP_NO_STRUCT_CONSTRUCTORS
    VULKAN_HPP_HANDLE_ERROR_OUT_OF_DATE_AS_SUCCESS)

# Other libraries the engine uses
target_link_libraries(engine
    PUBLIC  Vulkan::Vulkan glfw glm::glm
    PRIVATE tinyobjloader)

# Folders where #include looks for files
target_include_directories(engine
    PUBLIC  ${CMAKE_CURRENT_SOURCE_DIR}/src
    PRIVATE ${stb_SOURCE_DIR})

# ---- Shaders ----
set(SHADERS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/shaders")   # where the .slang source is
set(SPV_FILE "${CMAKE_BINARY_DIR}/shaders/slang.spv")    # where the result goes
file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/shaders")       # create that folder

find_program(SLANGC_EXECUTABLE slangc HINTS "$ENV{VULKAN_SDK}/Bin" REQUIRED)
file(GLOB SHADER_SLANG_SOURCES CONFIGURE_DEPENDS "${SHADERS_DIR}/*.slang")

add_custom_command(
    OUTPUT "${SPV_FILE}"
    COMMAND ${SLANGC_EXECUTABLE} ${SHADER_SLANG_SOURCES}
            -target spirv -profile spirv_1_4 -emit-spirv-directly
            -fvk-use-entrypoint-name
            -entry vertMain -entry fragMain
            -o "${SPV_FILE}"
    DEPENDS ${SHADER_SLANG_SOURCES}
    COMMENT "Compiling Slang shaders"
    VERBATIM)

add_custom_target(shaders ALL DEPENDS "${SPV_FILE}")
add_dependencies(engine shaders)