cmake_minimum_required(VERSION 3.31)
project(TalesOfPriston VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Optional: find Tucano Engine as a submodule or system-installed
# Option 1: Submodule
# add_subdirectory(B3DFramework)

# Option 2: system package (if installed)
# find_package(TucanoEngine REQUIRED)

# Game library
add_subdirectory(Source/Game)

# Server (if C++)
# add_subdirectory(Source/Server)

# Shared library
add_subdirectory(Source/Shared)

# Editor tools (future)
# add_subdirectory(Source/Editor)
