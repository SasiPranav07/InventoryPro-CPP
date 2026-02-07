cmake_minimum_required(VERSION 3.12)
project(InventoryPro-CPP VERSION 1.0.0 LANGUAGES CXX)

# Set C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable more warnings
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -pedantic)
endif()

# Source files
set(SOURCES
    src/main.cpp
    src/model/Product.cpp
    src/service/InventoryManager.cpp
    src/util/FileStorage.cpp
)

# Header files (for IDE organization)
set(HEADERS
    src/model/Product.h
    src/service/InventoryManager.h
    src/util/FileStorage.h
)

# Create executable
add_executable(InventoryPro ${SOURCES} ${HEADERS})

# Include directories
target_include_directories(InventoryPro PRIVATE src)

# Link filesystem library if needed (some compilers require explicit linking)
if(NOT MSVC)
    target_link_libraries(InventoryPro stdc++fs)
endif()

# Set output directory
set_target_properties(InventoryPro PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# Copy data directory to build directory
add_custom_command(TARGET InventoryPro POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory
    "${CMAKE_BINARY_DIR}/bin/data"
    COMMENT "Creating data directory in build folder"
)

# Print build information
message(STATUS "InventoryPro-CPP Configuration")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Compiler: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "  Build Type: ${CMAKE_BUILD_TYPE}")
