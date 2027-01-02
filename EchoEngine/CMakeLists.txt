cmake_minimum_required(VERSION 3.15)
project(EchoEngine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set output directory
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# GLAD
add_library(glad STATIC external/glad/src/glad.c)
target_include_directories(glad PUBLIC external/glad/include)

# GLFW - Platform specific
if(WIN32)
    set(GLFW_INCLUDE_DIR ${CMAKE_SOURCE_DIR}/external/glfw/include)
    set(GLFW_LIBRARY ${CMAKE_SOURCE_DIR}/external/glfw/lib-vc2022/glfw3.lib)
elseif(APPLE)
    set(GLFW_INCLUDE_DIR ${CMAKE_SOURCE_DIR}/external/glfw/include)
    set(GLFW_LIBRARY ${CMAKE_SOURCE_DIR}/external/glfw/lib-macos-arm64/libglfw3.a)
endif()

# Assimp
set(ASSIMP_INCLUDE_DIR ${CMAKE_SOURCE_DIR}/external/assimp/include)
set(ASSIMP_LIBRARY ${CMAKE_SOURCE_DIR}/external/assimp/lib/libassimp.a)


# IMGUI
add_library(imgui STATIC
    external/imgui/imgui.cpp
    external/imgui/imgui_draw.cpp
    external/imgui/imgui_tables.cpp
    external/imgui/imgui_widgets.cpp
    external/imgui/imgui_demo.cpp
    external/imgui/backends/imgui_impl_glfw.cpp
    external/imgui/backends/imgui_impl_opengl3.cpp
)
target_include_directories(imgui PUBLIC
    external/imgui
    external/imgui/backends
    ${GLFW_INCLUDE_DIR}
    external/glad/include
)

# Source files
set(SOURCES
    src/main.cpp
    src/renderer/shaders/shader.cpp
    src/renderer/texture.cpp
    src/renderer/core/window.cpp
    src/renderer/mesh.cpp
    src/renderer/renderer.cpp
)

set(HEADERS
    src/renderer/core/camera.h
    src/renderer/core/window.h
    src/renderer/shaders/shader.h
    src/renderer/texture.h
    src/renderer/mesh.h
    src/renderer/game_object.h
    src/renderer/renderer.h
    src/renderer/scene.h
)


# Executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/external
    ${GLFW_INCLUDE_DIR}
    ${ASSIMP_INCLUDE_DIR}
)

# Link libraries - Platform specific
if(WIN32)
    target_link_libraries(${PROJECT_NAME}
        glad
        ${GLFW_LIBRARY}
        imgui
        ${ASSIMP_LIBRARY}
        opengl32
    )
elseif(APPLE)
    target_link_libraries(${PROJECT_NAME}
        glad
        ${GLFW_LIBRARY}
        imgui
        ${ASSIMP_LIBRARY}
        "-framework OpenGL"
        "-framework Cocoa"
        "-framework IOKit"
        "-framework CoreVideo"
    )
endif()

# Copy shader files to build directory
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory
        $<TARGET_FILE_DIR:${PROJECT_NAME}>/shaders
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/src/renderer/shaders/vertexShader.txt
        $<TARGET_FILE_DIR:${PROJECT_NAME}>/shaders/vertexShader.txt
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/src/renderer/shaders/fragmentShader.txt
        $<TARGET_FILE_DIR:${PROJECT_NAME}>/shaders/fragmentShader.txt
    COMMENT "Copying shaders..."
)

# Copy texture files
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory
        $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/src/assets/container.jpg
        $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets/container.jpg
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/src/assets/awesomeface.png
        $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets/awesomeface.png
    COMMENT "Copying resources..."
)
