#include <exception>
#include <iostream>
#include <pargrep/cli.hpp>
#include <pargrep/search.hpp>
#include <span>
#include <filesystem>
#include <utility>
#include <vector>
#include <cstddef>
#include <thread>
#include <cstdint>
#include <algorithm>
#include "pargrep/matcher.hpp"

int main(int argc, char* argv[])
{
	try
	{
		const auto threadCount =
			static_cast<std::int32_t>(std::max(1U, std::thread::hardware_concurrency()));

		const std::span<const char* const> arguments(argv, static_cast<std::size_t>(argc));
		const auto option = pargrep::parseArguments(arguments.subspan(1));
		if (!option.helpText.empty())
		{
			std::print(std::cout, "{}", option.helpText);
			return 0;
		}

		const auto caseMode =
			option.ignoreCase ? pargrep::CaseMode::Insensitive : pargrep::CaseMode::Sensitive;

		const auto patternMode =
			option.useRegex ? pargrep::PatternMode::Regex : pargrep::PatternMode::Text;

		const pargrep::Matcher matcher(option.pattern, caseMode, patternMode);

		pargrep::SearchResult result;
		if (std::filesystem::is_directory(option.path))
			result = pargrep::searchDirectory(
				option.path, matcher, option.threadCount.value_or(threadCount), option.extensions);
		else
		{
			std::vector<pargrep::Match> fileMatches = pargrep::searchFile(option.path, matcher);
			if (!fileMatches.empty())
			{
				result.files.emplace_back(option.path, std::move(fileMatches));
			}
		}

		for (const auto& [filePath, matches] : result.files)
		{
			for (const auto& [lineNumber, text] : matches)
			{
				std::println(std::cout, "{}:{}:{}", filePath.string(), lineNumber, text);
			}
		}

		for (const auto& error : result.errors)
		{
			std::println(std::cerr, "pargrep: {}", error.message);
		}

		if (!result.errors.empty())
			return 2;

		return result.files.empty() ? 1 : 0;
	}
	catch (const std::exception& e)
	{
		std::println(std::cerr, "pargrep: {}", e.what());
		return 2;
	}
}
