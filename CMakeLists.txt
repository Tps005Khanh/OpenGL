#cmake -S . -B build -G "MinGW Makefiles" -DUSE_GLFW_STATIC=ON
#cmake --build build   
#glslangValidator --version //check syntax shader gl file 
#pacman -S mingw-w64-ucrt-x86_64-glslang //glslangValidator on msys2 ucrt64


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
# Find source files
# ============================================================

file(GLOB_RECURSE PROJECT_SOURCES
    CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/src/*.cpp
    ${CMAKE_SOURCE_DIR}/src/*.c
)

# ============================================================
# Find header files
# ============================================================

file(GLOB_RECURSE PROJECT_HEADERS
    CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/include/Project/*.h
    ${CMAKE_SOURCE_DIR}/include/Project/*.hpp
)

# ============================================================
# Create executable
# ============================================================

add_executable(OpenGLProject
    ${PROJECT_SOURCES}
    ${PROJECT_HEADERS}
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

