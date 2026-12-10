add_executable(translator_tests
    test_TokenType.cpp
    test_LexicalAnalyzer.cpp
    test_SyntaxAnalyzer.cpp
    test_PostfixConverter.cpp
    test_Evaluator.cpp
    test_Pipeline.cpp
    test_TranslatorErrors.cpp
)
target_link_libraries(translator_tests PRIVATE translator_core GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(translator_tests)
