file(GLOB_RECURSE CHISEL_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

# A program (.exe), plus the icon file
add_executable(chisel ${CHISEL_SOURCES} ${PROJECT_SOURCE_DIR}/resources/app.rc)

# This one line also gives chisel everything marked PUBLIC in the engine
target_link_libraries(chisel PRIVATE engine)

set_target_properties(chisel PROPERTIES OUTPUT_NAME "CHISEL")
result3d_deploy(chisel)