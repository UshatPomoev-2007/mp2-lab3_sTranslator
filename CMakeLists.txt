cmake_minimum_required(VERSION 3.16)
project(translator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(translator_lib STATIC
    src/lexer.cpp
    src/parser.cpp
    src/evaluator.cpp
    src/translator.cpp
    include/token.h
    include/translator.h
    include/stack.h
)

target_include_directories(translator_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(translator_lib PRIVATE /W4)
else()
    target_compile_options(translator_lib PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(translator src/main.cpp)
target_link_libraries(translator PRIVATE translator_lib)

option(BUILD_TESTING "Build tests" ON)
if(BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()