cmake_minimum_required(VERSION 3.20)
project(mips-assembler LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(mips-assembler
  src/commands.cpp
  src/converter.cpp
  src/instructions.cpp
  src/main.cpp
  src/registers.cpp
)

if(MSVC)
  target_compile_options(mips-assembler PRIVATE /W4)
else()
  target_compile_options(mips-assembler PRIVATE -Wall -Wextra)
endif()

enable_testing()
find_package(Python3 REQUIRED COMPONENTS Interpreter)
add_test(NAME baseline
  COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/run_tests.py $<TARGET_FILE:mips-assembler>
)
