#include "pargrep/search.hpp"
#include <gtest/gtest.h>
#include <sstream>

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

TEST(SearchStream, ReturnsMatchingLinesWithNumbers)
{
	std::istringstream input("cat\ndog\nblack cat\n");
	const auto matches = searchStream(input, "cat");

	ASSERT_EQ(matches.size(), 2);

	EXPECT_EQ(matches[0].lineNumber, 1);
	EXPECT_EQ(matches[0].text, "cat");

	EXPECT_EQ(matches[1].lineNumber, 3);
	EXPECT_EQ(matches[1].text, "black cat");
}

TEST(SearchStream, ReturnsEmptyWhenNothingMatches)
{
	std::istringstream input("cat\ndog\n");
	const auto matches = searchStream(input, "bird");

	EXPECT_TRUE(matches.empty());
}

TEST(SearchStream, ReturnsEmptyForEmptyStream)
{
	std::istringstream input("");
	const auto matches = searchStream(input, "cat");

	EXPECT_TRUE(matches.empty());
}

TEST(SearchStream, FindsMatchInLastLineWithoutNewline)
{
	std::istringstream input("dog\ncat");
	const auto matches = searchStream(input, "cat");

	ASSERT_EQ(matches.size(), 1);

	EXPECT_EQ(matches[0].lineNumber, 2);
	EXPECT_EQ(matches[0].text, "cat");
}

TEST(SearchStream, CountsEmptyLines)
{
	std::istringstream input("\n\ncat\n");
	const auto matches = searchStream(input, "cat");

	ASSERT_EQ(matches.size(), 1);

	EXPECT_EQ(matches[0].lineNumber, 3);
	EXPECT_EQ(matches[0].text, "cat");
}

TEST(SearchStream, ReportsLineOnceWhenPatternRepeats)
{
	std::istringstream input("cat cat cat\n");
	const auto matches = searchStream(input, "cat");

	ASSERT_EQ(matches.size(), 1);

	EXPECT_EQ(matches[0].lineNumber, 1);
	EXPECT_EQ(matches[0].text, "cat cat cat");
}