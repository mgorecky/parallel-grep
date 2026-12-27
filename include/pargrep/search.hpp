#pragma once
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>
#include <istream>
#include <filesystem>

namespace pargrep
{
	struct Match
	{
		std::size_t lineNumber;
		std::string text;
	};

	[[nodiscard]] bool containsText(std::string_view line, std::string_view pattern);
	[[nodiscard]] std::vector<Match> searchStream(std::istream& input, std::string_view pattern);
	[[nodiscard]] std::vector<Match> searchFile(const std::filesystem::path& path,
												std::string_view pattern);
} // namespace pargrep
