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
