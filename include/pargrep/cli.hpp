#pragma once
#include <filesystem>
#include <span>
#include <string>
#include <cstdint>
#include <optional>
#include <vector>

namespace pargrep
{
	struct Options
	{
		std::string pattern;
		std::filesystem::path path;
		std::optional<std::int32_t> threadCount = std::nullopt;
		std::string helpText;
		bool ignoreCase = false;
		std::vector<std::string> extensions;
		bool useRegex = false;
	};

	[[nodiscard]] Options parseArguments(std::span<const char* const> arguments);
} // namespace pargrep
