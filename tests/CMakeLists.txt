include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(translator_tests
    test_lexer.cpp
    test_parser.cpp
    test_evaluator.cpp
    test_translator.cpp
)

target_link_libraries(translator_tests PRIVATE
    translator_lib
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(translator_tests)