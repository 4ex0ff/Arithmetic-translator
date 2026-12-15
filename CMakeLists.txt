cmake_minimum_required(VERSION 3.30)
project(ArithmeticTranslator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(translator_core STATIC
    src/TokenType.cpp
    src/LexicalAnalyzer.cpp
    src/SyntaxAnalyzer.cpp
    src/PostfixConverter.cpp
    src/Evaluator.cpp
    src/Translator.cpp
    include/vector.hpp
    include/stack.hpp
    include/TokenType.hpp
    include/Token.hpp
    include/LexicalAnalyzer.hpp
    include/SyntaxAnalyzer.hpp
    include/PostfixConverter.hpp
    include/Evaluator.hpp
    include/Translator.hpp
    include/Errors.hpp
)
target_include_directories(translator_core PUBLIC include)

add_executable(translator_cli src/main.cpp)
target_link_libraries(translator_cli PRIVATE translator_core)

if(BUILD_TESTING)
    set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
    add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/gtest/googletest-1.18.0")
    add_subdirectory(test)
endif()
