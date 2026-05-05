cmake_minimum_required(VERSION 3.5.0)
project(snake-cpp VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/src/*.cpp
)

add_executable(snake-cpp ${SOURCES} "include/engine/gui.h" "src/engine/gui.cpp")

target_include_directories(snake-cpp PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/include/engine
    ${CMAKE_SOURCE_DIR}/include/renderer
    ${CMAKE_SOURCE_DIR}/include/vendor
    ${CMAKE_SOURCE_DIR}/libs/glad
    ${CMAKE_SOURCE_DIR}/libs/glfw
    ${CMAKE_SOURCE_DIR}/libs/imgui
    ${CMAKE_SOURCE_DIR}/libs/KHR
)

find_package(OpenGL REQUIRED)
target_link_libraries(snake-cpp PRIVATE OpenGL::GL)

target_link_libraries(snake-cpp PRIVATE
    ${CMAKE_SOURCE_DIR}/libs/glfw/glfw3.lib
)


add_custom_command(TARGET snake-cpp POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/resources
        $<TARGET_FILE_DIR:snake-cpp>/resources
)


add_custom_command(TARGET snake-cpp POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/libs/glfw/glfw3.dll
        $<TARGET_FILE_DIR:snake-cpp>/glfw3.dll
)


set_property(TARGET snake-cpp PROPERTY
    VS_DEBUGGER_WORKING_DIRECTORY
    $<TARGET_FILE_DIR:snake-cpp>
)


