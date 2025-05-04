cmake_minimum_required(VERSION 3.10.0)
project(makao_game VERSION 0.1.0 LANGUAGES C CXX)
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY  https://github.com/google/googletest.git
    GIT_TAG main
)
FetchContent_MakeAvailable(googletest)

set(PROJECT_SOURCES card.h card.cpp cards.h cards.cpp player.h player.cpp card_stack.h card_stack.cpp game.h game.cpp)

add_executable(makao_game_unittests unittests.cpp ${PROJECT_SOURCES})
add_executable(makao_game_play makao_game.cpp ${PROJECT_SOURCES})
target_link_libraries(makao_game_unittests PUBLIC gtest_main)