#pragma once
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>
#include <istream>
#include <filesystem>
#include <cstdint>

namespace pargrep
{
	enum class CaseMode
	{
		Sensitive,
		Insensitive
	};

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

	[[nodiscard]] bool containsText(std::string_view line, std::string_view pattern,
									CaseMode caseMode = CaseMode::Sensitive);
	[[nodiscard]] std::vector<Match> searchStream(std::istream& input, std::string_view pattern,
												  CaseMode caseMode = CaseMode::Sensitive);
	[[nodiscard]] std::vector<Match> searchFile(const std::filesystem::path& path,
												std::string_view pattern,
												CaseMode caseMode = CaseMode::Sensitive);
	[[nodiscard]] SearchResult searchDirectory(const std::filesystem::path& directory,
											   std::string_view pattern, std::int32_t threadCount,
											   CaseMode caseMode = CaseMode::Sensitive,
											   const std::vector<std::string>& extensions = {});
} // namespace pargrep
