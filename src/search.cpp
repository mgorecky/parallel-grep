#include "pargrep/search.hpp"
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <format>
#include <utility>
#include <cstdint>
#include <future>
#include "pargrep/thread_pool.hpp"
#include <algorithm>
#include <iterator>
#include <vector>
#include <cctype>
#include <ranges>

namespace pargrep
{
	static bool hasExtension(const std::filesystem::path& path,
							 const std::vector<std::string>& extensions)
	{
		if (extensions.empty())
			return true;

		const auto ext = path.extension().string();
		return std::ranges::contains(extensions, ext);
	}

	static char toLower(char c)
	{
		return static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
	}

	bool containsText(std::string_view line, std::string_view pattern, CaseMode caseMode)
	{
		if (caseMode == CaseMode::Sensitive)
			return line.contains(pattern);

		return std::ranges::contains_subrange(line | std::views::transform(toLower),
											  pattern | std::views::transform(toLower));
	}

	std::vector<Match> searchStream(std::istream& input, std::string_view pattern,
									CaseMode caseMode)
	{
		std::vector<Match> matches;
		std::string line;

		for (std::size_t lineNumber = 1; std::getline(input, line); ++lineNumber)
		{
			if (containsText(line, pattern, caseMode))
				matches.push_back({.lineNumber = lineNumber, .text = line});
		}

		return matches;
	}

	std::vector<Match> searchFile(const std::filesystem::path& path, std::string_view pattern,
								  CaseMode caseMode)
	{
		std::ifstream file(path);
		if (!file.is_open())
			throw std::runtime_error(std::format("cannot open file {}", path.string()));

		return searchStream(file, pattern, caseMode);
	}

	static SearchResult searchBatch(const std::vector<std::filesystem::path>& paths,
									std::string_view pattern, CaseMode caseMode)
	{
		SearchResult result;
		for (const auto& path : paths)
		{
			try
			{
				auto matches = searchFile(path, pattern, caseMode);
				if (matches.empty())
					continue;

				result.files.push_back({.path = path, .matches = std::move(matches)});
			}
			catch (const std::exception& e)
			{
				result.errors.push_back({.path = path, .message = e.what()});
			}
		}
		return result;
	}

	SearchResult searchDirectory(const std::filesystem::path& directory, std::string_view pattern,
								 std::int32_t threadCount, CaseMode caseMode,
								 const std::vector<std::string>& extensions)
	{
		SearchResult result;
		ThreadPool pool(threadCount);

		constexpr std::size_t batchSize = 64;
		std::vector<std::future<SearchResult>> pending;
		std::vector<std::filesystem::path> batch;
		const auto submitBatch = [&]
		{
			pending.push_back(pool.submit([paths = std::move(batch), pattern, caseMode]
										  { return searchBatch(paths, pattern, caseMode); }));
			batch.clear();
		};

		const auto appendBatch = [&](const std::filesystem::path& path)
		{
			batch.push_back(path);
			if (batch.size() >= batchSize)
				submitBatch();
		};

		constexpr auto options = std::filesystem::directory_options::skip_permission_denied;
		for (const auto& entry : std::filesystem::recursive_directory_iterator(directory, options))
		{
			try
			{
				if (!entry.is_regular_file())
					continue;

				if (!hasExtension(entry.path(), extensions))
					continue;

				appendBatch(entry.path());
			}
			catch (const std::exception& e)
			{
				result.errors.push_back({.path = entry.path(), .message = e.what()});
			}
		}

		if (!batch.empty())
			submitBatch();

		for (auto& future : pending)
		{
			auto batchResult = future.get();
			std::ranges::move(batchResult.files, std::back_inserter(result.files));
			std::ranges::move(batchResult.errors, std::back_inserter(result.errors));
		}

		return result;
	}
} // namespace pargrep