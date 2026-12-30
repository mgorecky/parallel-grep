#pragma once
#include <filesystem>
#include <span>
#include <string>

namespace pargrep
{
	struct Options
	{
		std::string pattern;
		std::filesystem::path path;
	};

	[[nodiscard]] Options parseArguments(std::span<const char* const> arguments);
} // namespace pargrep
