cmake_minimum_required(VERSION 3.28)
project(parallel-grep LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)
include(FetchContent)
FetchContent_Declare(
	cli11
	GIT_REPOSITORY https://github.com/CLIUtils/CLI11.git
	GIT_TAG v2.7.2
	GIT_SHALLOW TRUE
	SYSTEM
)
FetchContent_MakeAvailable(cli11)

add_library(grep_core src/search.cpp src/cli.cpp src/task_queue.cpp src/thread_pool.cpp src/matcher.cpp)
target_link_libraries(grep_core PUBLIC Threads::Threads PRIVATE CLI11::CLI11)
target_include_directories(grep_core PUBLIC include)

add_executable(pargrep app/main.cpp)
target_link_libraries(pargrep PRIVATE grep_core)

target_compile_options(grep_core PRIVATE -Wall -Wextra -Wpedantic -Wshadow -Wconversion)
target_compile_options(pargrep PRIVATE -Wall -Wextra -Wpedantic -Wshadow -Wconversion)

include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
