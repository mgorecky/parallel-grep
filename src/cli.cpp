#include "pargrep/cli.hpp"
#include <stdexcept>

namespace pargrep
{
	Options parseArguments(std::span<const char* const> arguments)
	{
		if (arguments.size() != 2)
		{
			throw std::invalid_argument("usage: pargrep PATTERN PATH");
		}

		Options options{.pattern = arguments[0], .path = arguments[1]};
		if (options.pattern.empty())
			throw std::invalid_argument("pattern cannot be empty");

		return options;
	}
} // namespace pargrep
