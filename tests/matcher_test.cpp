#include <gtest/gtest.h>
#include "pargrep/matcher.hpp"
#include <stdexcept>

using namespace pargrep;

TEST(Matcher, ReportsWhetherPatternOccurs)
{
	EXPECT_TRUE(Matcher("world").matches("hello world"));
	EXPECT_FALSE(Matcher("cat").matches("hello world"));
}

TEST(Matcher, IgnoresCaseWhenRequested)
{
	EXPECT_TRUE(Matcher("world", CaseMode::Insensitive).matches("Hello WORLD"));
	EXPECT_TRUE(Matcher("hello", CaseMode::Insensitive).matches("Hello WORLD"));
	EXPECT_TRUE(Matcher("HELLO", CaseMode::Insensitive).matches("Hello WORLD"));
	EXPECT_FALSE(Matcher("cat", CaseMode::Insensitive).matches("Hello WORLD"));
}

TEST(Matcher, IsCaseSensitive)
{
	EXPECT_TRUE(Matcher("Hello").matches("Hello"));
	EXPECT_FALSE(Matcher("hello").matches("Hello"));
}

TEST(Matcher, ReturnsFalseForEmptyLine)
{
	EXPECT_FALSE(Matcher("a").matches(""));
}

TEST(Matcher, ReturnsFalseWhenPatternIsLongerThanLine)
{
	EXPECT_FALSE(Matcher("abc").matches("ab"));
}

TEST(Matcher, ReturnsTrueForEmptyPattern)
{
	EXPECT_TRUE(Matcher("").matches("hello"));
}

TEST(Matcher, FindsRegexInLine)
{
	const auto matcher = Matcher("TODO|FIXME", CaseMode::Sensitive, PatternMode::Regex);
	EXPECT_TRUE(matcher.matches("// FIXME: x"));
	EXPECT_FALSE(matcher.matches("hello"));
}

TEST(Matcher, SupportsAnchorsInRegex)
{
	const auto matcher = Matcher("^cat", CaseMode::Sensitive, PatternMode::Regex);
	EXPECT_TRUE(matcher.matches("cat dog"));
	EXPECT_FALSE(matcher.matches("black cat"));
}

TEST(Matcher, IgnoresCaseInRegex)
{
	const auto matcher = Matcher("todo", CaseMode::Insensitive, PatternMode::Regex);
	EXPECT_TRUE(matcher.matches("// TODO: x"));
}

TEST(Matcher, TreatsPatternAsTextByDefault)
{
	EXPECT_FALSE(Matcher("a.b").matches("axb"));
}

TEST(Matcher, ThrowsOnInvalidRegex)
{
	EXPECT_THROW(Matcher("(", CaseMode::Sensitive, PatternMode::Regex), std::invalid_argument);
}
