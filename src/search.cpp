#include "pargrep/search.hpp"
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <format>
#include <utility>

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

	SearchResult searchDirectory(const std::filesystem::path& directory, std::string_view pattern)
	{
		SearchResult result;
		constexpr auto options = std::filesystem::directory_options::skip_permission_denied;

		for (const auto& entry : std::filesystem::recursive_directory_iterator(directory, options))
		{
			try
			{
				if (!entry.is_regular_file())
					continue;

				std::vector<Match> fileMatches = searchFile(entry.path(), pattern);
				if (fileMatches.empty())
					continue;

				result.files.push_back({.path = entry.path(), .matches = std::move(fileMatches)});
			}
			catch (const std::exception& e)
			{
				result.errors.push_back({.path = entry.path(), .message = e.what()});
			}
		}

		return result;
	}
} // namespace pargrep