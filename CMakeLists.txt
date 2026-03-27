cmake_minimum_required(VERSION 4.1)
project(RISCV_Disassembler CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
        main.cpp
        src/RVDisassembler.cpp
        src/RVInstruction.cpp
        src/ElfParser.cpp
)

set(EXEC_NAME "rvdisassem")

add_executable(${PROJECT_NAME} ${SOURCES})

set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME ${EXEC_NAME})

target_include_directories(${PROJECT_NAME} PRIVATE include)
