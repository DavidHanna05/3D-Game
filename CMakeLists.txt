cmake_minimum_required(VERSION 3.16)
project(3D-Game LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ---- Platform-specific settings ----
if(WIN32)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
    add_definitions(-DWIN32)
else()
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
endif()

# ---- Include directories ----
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/M1
    ${CMAKE_CURRENT_SOURCE_DIR}/M2
    ${CMAKE_CURRENT_SOURCE_DIR}/M3
    ${CMAKE_CURRENT_SOURCE_DIR}/M4
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# ---- Find dependencies ----
find_package(glfw3 3.3 REQUIRED)
find_package(assimp REQUIRED)

# GLAD is included as source (src/glad.c)
# GLM is header-only in include/glm
# stb_image is header-only (stb_image.h)

# ---- Executable ----
add_executable(3D-Game
    main.cpp
    src/glad.c
)

set_source_files_properties(src/glad.c PROPERTIES LANGUAGE C)

target_link_libraries(3D-Game PRIVATE
    glfw
    ${ASSIMP_LIBRARIES}
    ${GLFW_LIBRARIES}
    ${OPENGL_LIBRARIES}
)

# Platform-specific system libraries
if(LINUX)
    target_link_libraries(3D-Game PRIVATE
        dl pthread m X11 Xrandr Xinerama Xcursor Xi
    )
elseif(APPLE)
    find_library(COCOA Cocoa)
    find_library(IOKIT IOKit)
    find_library(COREVIDEO CoreVideo)
    target_link_libraries(3D-Game PRIVATE ${COCOA} ${IOKIT} ${COREVIDEO})
endif()

# Copy shaders to build directory so relative paths work
file(COPY shaders DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})

# On Windows, copy assimp DLL next to executable (mirrors .vcxproj PostBuildEvent)
if(WIN32)
    add_custom_command(TARGET 3D-Game POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${CMAKE_CURRENT_SOURCE_DIR}/assimp-vc143-mt.dll
            $<TARGET_FILE_DIR:3D-Game>
    )
endif()