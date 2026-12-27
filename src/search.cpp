#include "pargrep/search.hpp"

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
} // namespace pargrep