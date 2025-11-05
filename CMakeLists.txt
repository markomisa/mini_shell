cmake_minimum_required(VERSION 3.24)
project(mini_shell LANGUAGES CXX)

# Use modern C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)  # for VSCode/clangd

# =======================
# 1. Gather all source files
# =======================
# Explicitly include root main.cpp + everything in src/

file(GLOB_RECURSE MINI_SHELL_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_SOURCE_DIR}/main.cpp"
)

# Exclude any generated or build files (CMake itself)
list(FILTER MINI_SHELL_SOURCES EXCLUDE REGEX ".*/CMakeFiles/.*")
list(FILTER MINI_SHELL_SOURCES EXCLUDE REGEX ".*/build/.*")

# =======================
# 2. Define the executable
# =======================
add_executable(mini_shell ${MINI_SHELL_SOURCES})

# =======================
# 3. Include directories
# =======================
target_include_directories(mini_shell PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

# =======================
# 4. Compiler warnings
# =======================
target_compile_options(mini_shell PRIVATE -Wall -Wextra -pedantic)
