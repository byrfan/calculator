cmake_minimum_required(VERSION 3.16)
project(calculator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find wxWidgets (core + base are the minimum)
find_package(wxWidgets REQUIRED COMPONENTS core base)

# Use the variables from the legacy find module
include(${wxWidgets_USE_FILE})

# Your project source files (same directory as CMakeLists.txt)
add_executable(${PROJECT_NAME}
    main.cpp
)

# Link wxWidgets
target_link_libraries(${PROJECT_NAME} PRIVATE ${wxWidgets_LIBRARIES})

# Add include dirs
target_include_directories(${PROJECT_NAME} PRIVATE ${wxWidgets_INCLUDE_DIRS})

# Extra compile definitions (wxWidgets sets these)
target_compile_definitions(${PROJECT_NAME} PRIVATE ${wxWidgets_DEFINITIONS})

# Warnings
target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)

