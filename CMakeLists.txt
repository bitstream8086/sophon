cmake_minimum_required(VERSION 3.25)

project(Sophon
    VERSION 0.1.0
    DESCRIPTION "An on-demand personal learning and systems application"
    LANGUAGES CXX
)

add_library(sophon_options INTERFACE)
target_compile_features(sophon_options INTERFACE cxx_std_20)

target_compile_options(sophon_options INTERFACE
    $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-Wall -Wextra -Wpedantic>
)

add_library(sophon_core INTERFACE)
target_link_libraries(sophon_core INTERFACE sophon_options)
target_include_directories(sophon_core INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

add_executable(sophon src/main.cpp)
target_link_libraries(sophon PRIVATE sophon_core)

include(CTest)
if(BUILD_TESTING)
    add_executable(sophon_tests tests/version_test.cpp)
    target_link_libraries(sophon_tests PRIVATE sophon_core)
    add_test(NAME sophon.version COMMAND sophon_tests)

    add_executable(sophon_core_tests tests/core_test.cpp)
    target_link_libraries(sophon_core_tests PRIVATE sophon_core)
    add_test(NAME sophon.core COMMAND sophon_core_tests)
endif()
