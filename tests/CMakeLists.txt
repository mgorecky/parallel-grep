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

add_executable(search_tests search_test.cpp)
target_link_libraries(search_tests PRIVATE grep_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(search_tests PROPERTIES TIMEOUT 10)
