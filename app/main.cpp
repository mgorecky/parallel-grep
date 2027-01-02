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

int main(int argc, char* argv[])
{
	try
	{
		const auto threadCount =
			static_cast<std::int32_t>(std::max(1U, std::thread::hardware_concurrency()));

		const std::span<const char* const> arguments(argv, static_cast<std::size_t>(argc));
		const auto [pattern, path, requestedThreads, helpText] =
			pargrep::parseArguments(arguments.subspan(1));
		if (!helpText.empty())
		{
			std::print(std::cout, "{}", helpText);
			return 0;
		}

		pargrep::SearchResult result;
		if (std::filesystem::is_directory(path))
			result =
				pargrep::searchDirectory(path, pattern, requestedThreads.value_or(threadCount));
		else
		{
			std::vector<pargrep::Match> fileMatches = pargrep::searchFile(path, pattern);
			if (!fileMatches.empty())
			{
				result.files.emplace_back(path, std::move(fileMatches));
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
