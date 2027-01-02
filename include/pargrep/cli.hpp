#pragma once
#include <filesystem>
#include <span>
#include <string>
#include <cstdint>
#include <optional>

namespace pargrep
{
	struct Options
	{
		std::string pattern;
		std::filesystem::path path;
		std::optional<std::int32_t> threadCount = std::nullopt;
		std::string helpText;
	};

	[[nodiscard]] Options parseArguments(std::span<const char* const> arguments);
} // namespace pargrep
