#include "pargrep/search.hpp"
#include <fstream>
#include <stdexcept>
#include <format>

namespace pargrep
{
	bool containsText(std::string_view line, std::string_view pattern)
	{
		return line.contains(pattern);
	}

	std::vector<Match> searchStream(std::istream& input, std::string_view pattern)
	{
		std::vector<Match> matches;
		std::string line;

		for (std::size_t lineNumber = 1; std::getline(input, line); ++lineNumber)
		{
			if (containsText(line, pattern))
				matches.push_back({.lineNumber = lineNumber, .text = line});
		}

		return matches;
	}

	std::vector<Match> searchFile(const std::filesystem::path& path, std::string_view pattern)
	{
		std::ifstream file(path);
		if (!file.is_open())
			throw std::runtime_error(std::format("cannot open file {}", path.string()));

		return searchStream(file, pattern);
	}
} // namespace pargrep