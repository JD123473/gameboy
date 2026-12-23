CMAKE_MINIMUM_REQUIRED(VERSION 3.23)
PROJECT(myOwnBoy)

add_executable(test_instruction_set)


set(TEST_PATH "tests")
set(SRC_PATH "src")

FILE(GLOB_RECURSE src_c "src/*.c")
FILE(GLOB_RECURSE test_c "test/*.c")


target_sources(test_instruction_set PRIVATE 
  ${test_c}
  ${src_c})

