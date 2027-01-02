include(FetchContent)

set(INSTALL_GTEST OFF)
set(BUILD_GMOCK OFF)

FetchContent_Declare(
	googletest
	GIT_REPOSITORY https://github.com/google/googletest.git
	GIT_TAG v1.17.0
	GIT_SHALLOW TRUE
	SYSTEM
)
FetchContent_MakeAvailable(googletest)

add_executable(grep_tests search_test.cpp cli_test.cpp task_queue_test.cpp thread_pool_test.cpp matcher_test.cpp)
target_link_libraries(grep_tests PRIVATE grep_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(grep_tests PROPERTIES TIMEOUT 10)

add_test(NAME Cli.PrintsMatches COMMAND pargrep cat ${CMAKE_CURRENT_SOURCE_DIR}/data)
set_tests_properties(Cli.PrintsMatches PROPERTIES PASS_REGULAR_EXPRESSION "animals.txt:2:cat")

add_test(NAME Cli.FailsWhenNothingMatches COMMAND pargrep bird ${CMAKE_CURRENT_SOURCE_DIR}/data)
add_test(NAME Cli.RejectsEmptyPattern COMMAND pargrep "" ${CMAKE_CURRENT_SOURCE_DIR}/data)
add_test(NAME Cli.RejectsMissingArguments COMMAND pargrep ${CMAKE_CURRENT_SOURCE_DIR}/data)
add_test(NAME Cli.IgnoresCase COMMAND pargrep -i CAT ${CMAKE_CURRENT_SOURCE_DIR}/data)
add_test(NAME Cli.IgnoresCaseInSingleFile COMMAND pargrep -i CAT ${CMAKE_CURRENT_SOURCE_DIR}/data/animals.txt)
add_test(NAME Cli.FiltersByExtension COMMAND pargrep --ext "cpp,hpp" cat ${CMAKE_CURRENT_SOURCE_DIR}/data)
add_test(NAME Cli.SearchesWithRegex COMMAND pargrep --regex "^c.t$" ${CMAKE_CURRENT_SOURCE_DIR}/data)
add_test(NAME Cli.RejectsInvalidRegex COMMAND pargrep --regex "(" ${CMAKE_CURRENT_SOURCE_DIR}/data)

set_tests_properties(Cli.FailsWhenNothingMatches PROPERTIES WILL_FAIL ON)
set_tests_properties(Cli.RejectsEmptyPattern PROPERTIES PASS_REGULAR_EXPRESSION "pattern cannot be empty")
set_tests_properties(Cli.RejectsMissingArguments PROPERTIES PASS_REGULAR_EXPRESSION "PATH is required")
set_tests_properties(Cli.IgnoresCase PROPERTIES PASS_REGULAR_EXPRESSION "animals.txt:2:cat")
set_tests_properties(Cli.IgnoresCaseInSingleFile PROPERTIES PASS_REGULAR_EXPRESSION "animals.txt:2:cat")
set_tests_properties(Cli.FiltersByExtension PROPERTIES WILL_FAIL ON)
set_tests_properties(Cli.SearchesWithRegex PROPERTIES PASS_REGULAR_EXPRESSION "animals.txt:2:cat")
set_tests_properties(Cli.RejectsInvalidRegex PROPERTIES PASS_REGULAR_EXPRESSION "invalid regular expression")
