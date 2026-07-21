cmake_minimum_required(VERSION 3.20)

project(OpenGLProject LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ============================================================
# Option: GLFW Static / Dynamic
# ============================================================

option(USE_GLFW_STATIC
    "Use static GLFW library instead of dynamic GLFW library"
    ON
)

# ============================================================
# Source files
# ============================================================

add_executable(OpenGLProject
    src/main.cpp
    src/glad.c
)

# ============================================================
# Include directories
# ============================================================

target_include_directories(OpenGLProject PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)

# ============================================================
# GLFW
# ============================================================

if(USE_GLFW_STATIC)

    message(STATUS "Using static GLFW library")

    target_link_libraries(OpenGLProject PRIVATE
        ${CMAKE_SOURCE_DIR}/lib/libglfw3.a
        opengl32
        gdi32
        user32
        shell32
    )

else()

    message(STATUS "Using dynamic GLFW library")

    target_link_libraries(OpenGLProject PRIVATE
        ${CMAKE_SOURCE_DIR}/lib/libglfw3dll.a
        opengl32
    )

    # Copy glfw3.dll next to the executable
    add_custom_command(TARGET OpenGLProject POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/lib/glfw3.dll
        $<TARGET_FILE_DIR:OpenGLProject>
    )

endif()

# ============================================================
# Output directory
# ============================================================

set_target_properties(OpenGLProject PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY
    ${CMAKE_SOURCE_DIR}/bin
)

#cmake -S . -B build -G "MinGW Makefiles" -DUSE_GLFW_STATIC=ON
#cmake --build build   