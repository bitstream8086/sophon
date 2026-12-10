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

add_library(sophon_core STATIC
    src/persistence/database.cpp
    src/persistence/schema.cpp
    src/persistence/time.cpp
    src/persistence/ids.cpp
    src/persistence/sqlite_task_repository.cpp
    src/persistence/sqlite_subject_repository.cpp
    src/persistence/sqlite_assessment_repository.cpp
    src/persistence/sqlite_interest_repository.cpp
    src/persistence/sqlite_dotfile_repository.cpp
    src/core/dotfile_manager.cpp
    src/core/arxiv_article_discovery.cpp
)
target_link_libraries(sophon_core PUBLIC sophon_options)
target_include_directories(sophon_core PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_link_libraries(sophon_core PUBLIC sqlite3 curl)

add_executable(sophon src/main.cpp)
target_link_libraries(sophon PRIVATE sophon_core)

add_executable(sophon_aiui src/aiui/main.cpp)
target_link_libraries(sophon_aiui PRIVATE sophon_core)

include(FetchContent)
FetchContent_Declare(ftxui
    GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI.git
    GIT_TAG v5.0.0
)
FetchContent_MakeAvailable(ftxui)

add_executable(sophon_tui src/tui/main.cpp)
target_link_libraries(sophon_tui PRIVATE sophon_core ftxui::screen ftxui::dom ftxui::component)

FetchContent_Declare(asio
    GIT_REPOSITORY https://github.com/chriskohlhoff/asio.git
    GIT_TAG asio-1-30-2
)
FetchContent_MakeAvailable(asio)
set(ASIO_INCLUDE_DIR ${asio_SOURCE_DIR}/asio/include CACHE PATH "asio include" FORCE)

FetchContent_Declare(crow
    GIT_REPOSITORY https://github.com/CrowCpp/Crow.git
    GIT_TAG v1.2.0
)
FetchContent_MakeAvailable(crow)

add_executable(sophon_web src/web/main.cpp)
target_link_libraries(sophon_web PRIVATE sophon_core Crow::Crow)

include(CTest)
if(BUILD_TESTING)
    add_executable(sophon_tests tests/version_test.cpp)
    target_link_libraries(sophon_tests PRIVATE sophon_core)
    add_test(NAME sophon.version COMMAND sophon_tests)

    add_executable(sophon_core_tests tests/core_test.cpp)
    target_link_libraries(sophon_core_tests PRIVATE sophon_core)
    add_test(NAME sophon.core COMMAND sophon_core_tests)

    add_executable(sophon_persistence_tests tests/persistence_test.cpp)
    target_link_libraries(sophon_persistence_tests PRIVATE sophon_core)
    add_test(NAME sophon.persistence COMMAND sophon_persistence_tests)

    add_executable(sophon_task_service_tests tests/task_service_test.cpp)
    target_link_libraries(sophon_task_service_tests PRIVATE sophon_core)
    add_test(NAME sophon.task_service COMMAND sophon_task_service_tests)

    add_executable(sophon_learning_tests tests/learning_test.cpp)
    target_link_libraries(sophon_learning_tests PRIVATE sophon_core)
    add_test(NAME sophon.learning COMMAND sophon_learning_tests)

    add_executable(sophon_research_dotfiles_tests tests/research_dotfiles_test.cpp)
    target_link_libraries(sophon_research_dotfiles_tests PRIVATE sophon_core)
    add_test(NAME sophon.research_dotfiles COMMAND sophon_research_dotfiles_tests)
endif()
