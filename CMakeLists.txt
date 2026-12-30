cmake_minimum_required(VERSION 3.16)
project(SuggestionTrie LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(trie STATIC src/Trie.cpp src/Predictor.cpp)
target_include_directories(trie PUBLIC include)

add_executable(SuggestionTrie examples/main.cpp src/Suggestion.cpp)
target_link_libraries(SuggestionTrie PRIVATE trie)

include(CTest)
if (BUILD_TESTING)
    add_executable(trie_test tests/trie_test.cpp)
    target_link_libraries(trie_test PRIVATE trie)
    add_test(NAME trie_test COMMAND trie_test)
endif ()
