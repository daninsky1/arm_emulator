cmake_minimum_required(VERSION 4.3)
project(nokia2280)

set(CMAKE_CXX_STANDARD 20)

add_executable(nokia_2280 src/main.cpp
        src/upp8m/arm7tdmi.cpp
        src/upp8m/arm7tdmi.h
        src/upp8m/arm7tdmi.h
        src/upp8m/arm7tdmi.h
        src/upp8m/memory.cpp
        src/upp8m/memory.h
        src/upp8m/arm7tdmi.cpp
        src/upp8m/instruction_util.h
        src/upp8m/instruction_util.cpp
        src/toolchain/elf_parser.cpp
        src/toolchain/elf_parser.h
        src/upp8m/instruction_consts.h
        src/upp8m/instruction_data.h
        src/upp8m/exception.cpp
        src/upp8m/exception.h
        src/upp8m/register.h)
