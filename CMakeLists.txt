cmake_minimum_required(VERSION 3.30)
set(PROJECT_NAME todos)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)
set(BINARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${BINARY_OUTPUT_DIRECTORY})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${BINARY_OUTPUT_DIRECTORY})
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${BINARY_OUTPUT_DIRECTORY})
project(${PROJECT_NAME} CXX C)
# Set CMake Build Type
set(CMAKE_BUILD_TYPE Debug)

set(TODOS_COMPILER_FLAGS -m32 -Wall -Wextra -Wpedantic -Werror=return-type -Werror=uninitialized -Werror=nonnull -Werror=null-dereference -Werror=strict-aliasing -Werror=undef -Werror=sign-compare -fno-omit-frame-pointer -fno-pic -fno-pie)

add_link_options(
    -m32
    -no-pie
)

set(TODOS_COMPILER_FLAGS 
    ${TODOS_COMPILER_FLAGS} 
    -ffreestanding
    -fno-rtti
    -fno-exceptions
    -nostdlib
    -nodefaultlibs
    -mno-red-zone
    -fno-stack-protector
)

add_library(${PROJECT_NAME} STATIC
    src/bootloader/kernel_loader.c
    src/kernel/lib/stb_sprintf.c

    src/kernel/main.cpp
    src/kernel/allocator_interface.cpp
    src/kernel/operator_new.cpp
    src/kernel/system.cpp

    src/kernel/drivers/vga.cpp
    src/kernel/drivers/driver.cpp
    src/kernel/drivers/driver_manager.cpp
    src/kernel/compiler_builtins.cpp
)

target_compile_options(${PROJECT_NAME} PRIVATE ${TODOS_COMPILER_FLAGS})

target_include_directories(${PROJECT_NAME} PRIVATE src/include)
target_include_directories(${PROJECT_NAME} PRIVATE include)
target_include_directories(${PROJECT_NAME} PRIVATE /home/noerlol/C-Projects/Libraries/kSTL/include)
# see, no dependencies!!!
target_link_directories(${PROJECT_NAME} PRIVATE /home/noerlol/C-Projects/Libraries/kSTL/bin)
target_link_libraries(${PROJECT_NAME} PRIVATE kstl)
