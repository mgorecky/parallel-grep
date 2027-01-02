#include "pargrep/cli.hpp"
#include "gtest/gtest.h"
#include <array>
#include <span>
#include <stdexcept>

using namespace pargrep;

TEST(CliArguments, ReturnsPatternAndPath)
{
	const std::array arguments{"TODO", "src"};
	const auto options = parseArguments(arguments);

	EXPECT_EQ(options.pattern, "TODO");
	EXPECT_EQ(options.path, "src");
}

TEST(CliArguments, ThrowsWhenArgumentsAreMissing)
{
	const std::array arguments{"TODO"};
	EXPECT_THROW(static_cast<void>(parseArguments(arguments)), std::invalid_argument);
}

TEST(CliArguments, ThrowsWhenThereAreTooManyArguments)
{
	const std::array arguments{"TODO", "src", "extra"};
	EXPECT_THROW(static_cast<void>(parseArguments(arguments)), std::invalid_argument);
}

TEST(CliArguments, ThrowsOnEmptyPattern)
{
	const std::array arguments{"", "src"};
	EXPECT_THROW(static_cast<void>(parseArguments(arguments)), std::invalid_argument);
}

TEST(CliArguments, ReadsThreadCount)
{
	const std::array arguments{"-j", "8", "TODO", "src"};
	const auto options = parseArguments(arguments);

	EXPECT_EQ(options.threadCount, 8);
	EXPECT_EQ(options.pattern, "TODO");
	EXPECT_EQ(options.path, "src");
}

TEST(CliArguments, LeavesThreadCountEmptyByDefault)
{
	const std::array arguments{"TODO", "src"};
	const auto options = parseArguments(arguments);

	EXPECT_FALSE(options.threadCount.has_value());
}

TEST(CliArguments, ThrowsWhenThreadCountIsMissing)
{
	const std::array arguments{"-j"};
	EXPECT_THROW(static_cast<void>(parseArguments(arguments)), std::invalid_argument);
}

TEST(CliArguments, ThrowsOnInvalidThreadCount)
{
	for (const auto& invalid : {"abc", "4abc", "0", "-1", "257"})
	{
		const std::array arguments{"-j", invalid, "TODO", "src"};
		EXPECT_THROW(static_cast<void>(parseArguments(arguments)), std::invalid_argument);
	}
}

TEST(CliArguments, AcceptsThreadCountAfterPath)
{
	const std::array arguments{"TODO", "src", "-j", "8"};
	const auto options = parseArguments(arguments);

	EXPECT_EQ(options.threadCount, 8);
	EXPECT_EQ(options.pattern, "TODO");
	EXPECT_EQ(options.path, "src");
}

TEST(CliArguments, ReturnsHelpText)
{
	const std::array arguments{"--help"};
	const auto options = parseArguments(arguments);

	EXPECT_FALSE(options.helpText.empty());
}

TEST(CliArguments, ReturnsIgnoreCase)
{
	const std::array arguments{"-i", "TODO", "src"};
	EXPECT_TRUE(parseArguments(arguments).ignoreCase);

	const std::array defaults{"TODO", "src"};
	EXPECT_FALSE(parseArguments(defaults).ignoreCase);
}

TEST(CliArguments, ReturnsExtensions)
{
	const std::array arguments{"--ext", "cpp,hpp", "TODO", "src"};
	const auto options = parseArguments(arguments);

	ASSERT_EQ(options.extensions.size(), 2);
	EXPECT_EQ(options.extensions[0], ".cpp");
	EXPECT_EQ(options.extensions[1], ".hpp");
}

TEST(CliArguments, AcceptsExtensionsWithDot)
{
	const std::array arguments{"--ext", ".cpp,.hpp", "TODO", "src"};
	const auto options = parseArguments(arguments);

	ASSERT_EQ(options.extensions.size(), 2);
	EXPECT_EQ(options.extensions[0], ".cpp");
	EXPECT_EQ(options.extensions[1], ".hpp");
}

TEST(CliArguments, ThrowsOnEmptyExtension)
{
	const std::array arguments{"--ext", "", "TODO", "src"};
	EXPECT_THROW(static_cast<void>(parseArguments(arguments)), std::invalid_argument);
}

TEST(CliArguments, ReturnsUseRegex)
{
	const std::array arguments{"--regex", "TODO", "src"};
	EXPECT_TRUE(parseArguments(arguments).useRegex);

	const std::array defaults{"TODO", "src"};
	EXPECT_FALSE(parseArguments(defaults).useRegex);
}
