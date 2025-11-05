# mini_shell
mini-shell

🐚 C++ Mini Shell (Command Line Interpreter)

This project implements a basic Command Line Interpreter (CLI) using the C++20 standard. It's built for portability and easy management using CMake, providing a robust foundation for parsing and executing terminal commands.

💡 Key Features

Language Standard: Pure C++20.

Build System: CMake for cross-platform compatibility (Linux, macOS, Windows).

Code Quality: Strictly configured with compiler warnings (-Wall -Wextra -pedantic).

Structure: Modular design using separate include/ and src/ directories.

🚀 Building and Running the Project (CMake Workflow)

Follow these steps to successfully configure, build, and run the mini_shell application on any supported platform.

Prerequisites

A C++ compiler with C++20 support (GCC 10+ or Clang 10+ recommended).

CMake (version 3.24 or higher).

Make (or Ninja, which CMake will use for the actual compilation).

Build Steps

Clone the Repository:

git clone https://github.com/markomisa/mini_shell.git
cd mini-shell


Configure and Generate:
Create a dedicated build directory and run CMake from inside it. The .. tells CMake to look for CMakeLists.txt in the parent directory.

mkdir build
cd build
cmake ..


Compile the Application:
Use the generic CMake build command to start the compilation process (this internally calls make or the equivalent tool).

cmake --build .


Run the Shell:
The executable file (mini_shell) is now located inside the build directory.

./mini_shell


🗑️ Cleaning the Project

To remove all generated files and start a fresh build, simply delete the build directory:

cd ..
rm -rf build


🗂️ Project Structure

File/Directory

Purpose

CMakeLists.txt

Main build configuration file for CMake.

main.cpp

The primary entry point for the shell application.

include/

Stores all project header files (.h or .hpp).

src/

Stores all C++ source files (.cpp) implementing the logic.