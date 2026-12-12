file(GLOB_RECURSE SANDBOX_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

# A program (.exe), plus the icon file
add_executable(sandbox ${SANDBOX_SOURCES} ${PROJECT_SOURCE_DIR}/resources/app.rc)

# This one line also gives sandbox everything marked PUBLIC in the engine
target_link_libraries(sandbox PRIVATE engine)

set_target_properties(sandbox PROPERTIES OUTPUT_NAME "Sandbox")
result3d_deploy(sandbox)