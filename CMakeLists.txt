cmake_minimum_required(VERSION 3.25)
project(crc_tool VERSION 0.1.0 DESCRIPTION "Second Golden Path consumer: C++17 CLI" LANGUAGES CXX)

option(CRC_TOOL_BUILD_TESTS "Build the unit tests" ${PROJECT_IS_TOP_LEVEL})

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(crc STATIC src/crc.cpp)
target_include_directories(crc PUBLIC include)
target_compile_options(crc PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Werror)

add_executable(crc-tool app/main.cpp)
target_link_libraries(crc-tool PRIVATE crc)
target_compile_options(crc-tool PRIVATE -Wall -Wextra -Werror)

if(CRC_TOOL_BUILD_TESTS)
  enable_testing()
  add_executable(test_crc tests/test_crc.cpp)
  target_link_libraries(test_crc PRIVATE crc)
  foreach(case IN ITEMS check_values empty bit_flip)
    add_test(NAME crc.${case} COMMAND test_crc ${case})
  endforeach()
  # Smoke test of the shipped executable itself.
  add_test(NAME crc-tool.smoke COMMAND crc-tool 123456789)
  set_tests_properties(crc-tool.smoke PROPERTIES PASS_REGULAR_EXPRESSION "crc16=0x29B1 crc32=0xCBF43926")
endif()
