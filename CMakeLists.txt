
cmake_minimum_required(VERSION 3.10)
project(malloc_lab)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -O2 -g")

# Add source files
set(SOURCES
    mm.c
    memlib.c
    mdriver.c
)

# Create executable
add_executable(code ${SOURCES})

# Set output name to "code" as required by OJ
set_target_properties(code PROPERTIES OUTPUT_NAME "code")
