#include "pargrep/cli.hpp"
#include <stdexcept>
#include <string_view>
#include <system_error>
#include <charconv>

namespace pargrep
{
	static std::int32_t parseThreadCount(std::string_view text)
	{
		std::int32_t value = 0;
		const char* end = text.data() + text.size();
		const auto [position, error] = std::from_chars(text.data(), end, value);

		if (error != std::errc{} || position != end || value < 1 || value > 256)
			throw std::invalid_argument("thread count must be an integer between 1 and 256");

		return value;
	}

	Options parseArguments(std::span<const char* const> arguments)
	{
		std::optional<std::int32_t> threadCount = std::nullopt;

		using namespace std::string_view_literals;
		if (!arguments.empty() && arguments[0] == "-j"sv)
		{
			if (arguments.size() < 3)
				throw std::invalid_argument("usage: pargrep [-j N] PATTERN PATH");

			threadCount = parseThreadCount(arguments[1]);
			arguments = arguments.subspan(2);
		}

		if (arguments.size() != 2)
		{
			throw std::invalid_argument("usage: pargrep [-j N] PATTERN PATH");
		}

		Options options{.pattern = arguments[0], .path = arguments[1], .threadCount = threadCount};
		if (options.pattern.empty())
			throw std::invalid_argument("pattern cannot be empty");

		return options;
	}
} // namespace pargrep
