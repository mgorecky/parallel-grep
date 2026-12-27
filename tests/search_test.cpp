#include "pargrep/search.hpp"
#include <gtest/gtest.h>

using namespace pargrep;

TEST(ContainsText, ReportsWhetherPatternOccurs)
{
	EXPECT_TRUE(containsText("hello world", "world"));
	EXPECT_FALSE(containsText("hello world", "cat"));
}

TEST(ContainsText, IsCaseSensitive)
{
	EXPECT_TRUE(containsText("Hello", "Hello"));
	EXPECT_FALSE(containsText("Hello", "hello"));
}

TEST(ContainsText, ReturnsFalseForEmptyLine)
{
	EXPECT_FALSE(containsText("", "a"));
}

TEST(ContainsText, ReturnsFalseWhenPatternIsLongerThanLine)
{
	EXPECT_FALSE(containsText("ab", "abc"));
}

TEST(ContainsText, ReturnsTrueForEmptyPattern)
{
	EXPECT_TRUE(containsText("hello", ""));
}