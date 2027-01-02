#pragma once
#include <cstddef>
#include <string>
#include <vector>
#include <istream>
#include <filesystem>
#include <cstdint>
#include "pargrep/matcher.hpp"

namespace pargrep
{
	struct Match
	{
		std::size_t lineNumber;
		std::string text;

		bool operator==(const Match&) const = default;
	};

	struct FileMatches
	{
		std::filesystem::path path;
		std::vector<Match> matches;

		bool operator==(const FileMatches&) const = default;
	};

	struct FileError
	{
		std::filesystem::path path;
		std::string message;
	};

	struct SearchResult
	{
		std::vector<FileMatches> files;
		std::vector<FileError> errors;
	};

	[[nodiscard]] std::vector<Match> searchStream(std::istream& input, const Matcher& matcher);
	[[nodiscard]] std::vector<Match> searchFile(const std::filesystem::path& path,
												const Matcher& matcher);
	[[nodiscard]] SearchResult searchDirectory(const std::filesystem::path& directory,
											   const Matcher& matcher, std::int32_t threadCount,
											   const std::vector<std::string>& extensions = {});
} // namespace pargrep
