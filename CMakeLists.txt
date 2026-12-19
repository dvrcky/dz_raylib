cmake_minimum_required(VERSION 3.20)
project(highway_sim VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Generate compile_commands.json for clangd / LSP (used by build/ + symlink).
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Default to Release when the generator has no build type (Ninja, Makefiles).
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# ---------------------------------------------------------------------------
# raylib: built from source as a static library (libraylib.a), no examples.
# ---------------------------------------------------------------------------
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

include(FetchContent)
FetchContent_Declare(raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG        5.5
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(raylib)

# ---------------------------------------------------------------------------
# Target
# ---------------------------------------------------------------------------
add_executable(highway
    src/main.cc
    src/car.cc
    src/main.hh
    src/car.hh
)

target_include_directories(highway PRIVATE src)
target_link_libraries(highway PRIVATE raylib)

# ---------------------------------------------------------------------------
# Platform / packaging
# ---------------------------------------------------------------------------
if(MSVC)
    # Static CRT so the .exe does not need vcruntime140.dll.
    set_property(TARGET highway PROPERTY
        MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
elseif(MINGW)
    # Statically link libstdc++/libgcc/winpthread.
    target_link_options(highway PRIVATE
        -static -static-libgcc -static-libstdc++)
endif()

if(WIN32)
    # No console window behind the game.
    set_target_properties(highway PROPERTIES WIN32_EXECUTABLE TRUE)
endif()

# Put the binary in a predictable place: <build>/bin/
set_target_properties(highway PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

add_custom_command(TARGET highway POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:highway>/assets"
)
