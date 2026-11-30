cmake_minimum_required(VERSION 3.15)
project(common C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

include(${CMAKE_BINARY_DIR}/conan_toolchain.cmake)

option(BUILD_TESTS "Build tests" ON)
option(BUILD_EXAMPLES "Build examples" ON)

# to avoid passing -DCMAKE_EXPORT_COMPILE_COMMANDS=1 all the time
# DCMAKE_EXPORT_COMPILE_COMMANDS creates compile_commands.json for vscode/cursor
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(GLOB SRC
    src/alloc/allocator.c
    src/alloc/dummy_alloc.c
    src/alloc/sys_alloc.c
    src/alloc/arena_alloc.c
    src/alloc/buffer_arena.c
    src/alloc/malloc_arena.c
    src/array.c
    src/list.c
    src/rb_tree.c
    src/str.c
    src/utils.c
)

add_library(${PROJECT_NAME} SHARED ${SRC})

target_compile_options(${PROJECT_NAME} PRIVATE
    $<$<C_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion>
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion>
    $<$<C_COMPILER_ID:MSVC>:/W4>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)

# Define COMMON_BUILD_DLL when building the DLL
target_compile_definitions(${PROJECT_NAME} PRIVATE COMMON_BUILD_DLL PUBLIC COMMON_SHARED)

target_include_directories(common PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Build tests if enabled
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(test)
endif()

if(BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

# Optional: Install target (headers + library + CMake package config)
install(TARGETS common
    EXPORT commonTargets
    ARCHIVE DESTINATION lib  # For STATIC lib
    LIBRARY DESTINATION lib  # For SHARED lib
)
install(EXPORT commonTargets NAMESPACE common:: DESTINATION lib/cmake/common)

include(CMakePackageConfigHelpers)
configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/commonConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/commonConfig.cmake
    INSTALL_DESTINATION lib/cmake/common
)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/commonConfig.cmake DESTINATION lib/cmake/common)
install(DIRECTORY include/ DESTINATION include)

# Auto-symlink to project root
if(CMAKE_EXPORT_COMPILE_COMMANDS)
    execute_process(
        COMMAND ${CMAKE_COMMAND} -E create_symlink
        ${CMAKE_BINARY_DIR}/compile_commands.json
        ${CMAKE_SOURCE_DIR}/compile_commands.json
    )
endif()
