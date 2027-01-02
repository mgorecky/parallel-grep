#include "pargrep/search.hpp"
#include <gtest/gtest.h>
#include <sstream>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <algorithm>
#include <format>
#include <cstdint>

using namespace pargrep;

TEST(ContainsText, ReportsWhetherPatternOccurs)
{
	EXPECT_TRUE(containsText("hello world", "world"));
	EXPECT_FALSE(containsText("hello world", "cat"));
}

TEST(ContainsText, IgnoresCaseWhenRequested)
{
	EXPECT_TRUE(containsText("Hello WORLD", "world", CaseMode::Insensitive));
	EXPECT_TRUE(containsText("Hello WORLD", "hello", CaseMode::Insensitive));
	EXPECT_TRUE(containsText("Hello WORLD", "HELLO", CaseMode::Insensitive));
	EXPECT_FALSE(containsText("Hello WORLD", "cat", CaseMode::Insensitive));
}

TEST(ContainsText, IsCaseSensitive)
{
	EXPECT_TRUE(containsText("Hello", "Hello"));
	EXPECT_FALSE(containsText("Hello", "hello"));
}

TEST(ContainsText, ReturnsFalseForEmptyLine)
{
	EXPECT_FALSE(containsText("", "a"));
}

TEST(ContainsText, ReturnsFalseWhenPatternIsLongerThanLine)
{
	EXPECT_FALSE(containsText("ab", "abc"));
}

TEST(ContainsText, ReturnsTrueForEmptyPattern)
{
	EXPECT_TRUE(containsText("hello", ""));
}

TEST(SearchStream, ReturnsMatchingLinesWithNumbers)
{
	std::istringstream input("cat\ndog\nblack cat\n");
	const auto matches = searchStream(input, "cat");

	ASSERT_EQ(matches.size(), 2);

	EXPECT_EQ(matches[0].lineNumber, 1);
	EXPECT_EQ(matches[0].text, "cat");

	EXPECT_EQ(matches[1].lineNumber, 3);
	EXPECT_EQ(matches[1].text, "black cat");
}

TEST(SearchStream, ReturnsEmptyWhenNothingMatches)
{
	std::istringstream input("cat\ndog\n");
	const auto matches = searchStream(input, "bird");

	EXPECT_TRUE(matches.empty());
}

TEST(SearchStream, ReturnsEmptyForEmptyStream)
{
	std::istringstream input("");
	const auto matches = searchStream(input, "cat");

	EXPECT_TRUE(matches.empty());
}

TEST(SearchStream, FindsMatchInLastLineWithoutNewline)
{
	std::istringstream input("dog\ncat");
	const auto matches = searchStream(input, "cat");

	ASSERT_EQ(matches.size(), 1);

	EXPECT_EQ(matches[0].lineNumber, 2);
	EXPECT_EQ(matches[0].text, "cat");
}

TEST(SearchStream, CountsEmptyLines)
{
	std::istringstream input("\n\ncat\n");
	const auto matches = searchStream(input, "cat");

	ASSERT_EQ(matches.size(), 1);

	EXPECT_EQ(matches[0].lineNumber, 3);
	EXPECT_EQ(matches[0].text, "cat");
}

TEST(SearchStream, ReportsLineOnceWhenPatternRepeats)
{
	std::istringstream input("cat cat cat\n");
	const auto matches = searchStream(input, "cat");

	ASSERT_EQ(matches.size(), 1);

	EXPECT_EQ(matches[0].lineNumber, 1);
	EXPECT_EQ(matches[0].text, "cat cat cat");
}

TEST(SearchStream, KeepsOriginalTextWhenIgnoringCase)
{
	std::istringstream input("Hello World\n");
	const auto matches = searchStream(input, "hello", CaseMode::Insensitive);

	ASSERT_EQ(matches.size(), 1);

	EXPECT_EQ(matches[0].lineNumber, 1);
	EXPECT_EQ(matches[0].text, "Hello World");
}

TEST(SearchFile, ReturnsMatchesFromFile)
{
	const auto path = std::filesystem::temp_directory_path() / "pargrep_search_file_test.txt";
	{
		std::ofstream file(path);
		file << "dog\ncat\n";
	}

	const auto matches = searchFile(path, "cat");
	std::filesystem::remove(path);

	ASSERT_EQ(matches.size(), 1);

	EXPECT_EQ(matches[0].lineNumber, 2);
	EXPECT_EQ(matches[0].text, "cat");
}

TEST(SearchFile, ThrowsWhenFileDoesNotExist)
{
	const auto path = std::filesystem::temp_directory_path() / "not_exist_file.txt";
	EXPECT_THROW(static_cast<void>(searchFile(path, "cat")), std::runtime_error);
}

class SearchDirectory : public testing::Test
{
protected:
	void SetUp() override
	{
		const std::string testName = testing::UnitTest::GetInstance()->current_test_info()->name();
		directory = std::filesystem::temp_directory_path() / ("pargrep_" + testName);

		std::filesystem::remove_all(directory);
		std::filesystem::create_directories(directory);
	}

	void TearDown() override { std::filesystem::remove_all(directory); }

	void writeFile(const std::filesystem::path& relativePath, std::string_view content)
	{
		const auto path = directory / relativePath;
		std::filesystem::create_directories(path.parent_path());

		std::ofstream file(path);
		ASSERT_TRUE(file.is_open()) << "cannot create " << path;
		file << content;
	}

	std::filesystem::path directory;
};

TEST_F(SearchDirectory, FindsMatchesInNestedDirectories)
{
	writeFile("a.txt", "dog\ncat\n");
	writeFile("sub/deep/b.txt", "cat\n");

	auto result = searchDirectory(directory, "cat", 2);

	ASSERT_EQ(result.files.size(), 2);
	EXPECT_TRUE(result.errors.empty());

	std::ranges::sort(result.files, {}, &FileMatches::path);

	EXPECT_EQ(result.files[0].path, directory / "a.txt");
	EXPECT_EQ(result.files[0].matches[0].lineNumber, 2);
	EXPECT_EQ(result.files[0].matches[0].text, "cat");

	EXPECT_EQ(result.files[1].path, directory / "sub/deep/b.txt");
	EXPECT_EQ(result.files[1].matches[0].lineNumber, 1);
	EXPECT_EQ(result.files[1].matches[0].text, "cat");
}

TEST_F(SearchDirectory, SkipsFilesWithoutMatches)
{
	writeFile("match.txt", "cat\n");
	writeFile("other.txt", "dog\n");

	const auto result = searchDirectory(directory, "cat", 2);

	ASSERT_EQ(result.files.size(), 1);
	EXPECT_TRUE(result.errors.empty());

	EXPECT_EQ(result.files[0].path, directory / "match.txt");
}

TEST_F(SearchDirectory, ReturnsEmptyForEmptyDirectory)
{
	const auto result = searchDirectory(directory, "cat", 2);

	EXPECT_TRUE(result.files.empty());
	EXPECT_TRUE(result.errors.empty());
}

TEST_F(SearchDirectory, ThrowsWhenDirectoryDoesNotExist)
{
	EXPECT_THROW(static_cast<void>(searchDirectory(directory / "missing", "cat", 2)),
				 std::filesystem::filesystem_error);
}

TEST_F(SearchDirectory, ReportsErrorAndContinues)
{
	writeFile("a.txt", "cat\n");
	std::filesystem::create_symlink("loop", directory / "loop");

	const auto result = searchDirectory(directory, "cat", 2);

	ASSERT_EQ(result.files.size(), 1);
	ASSERT_EQ(result.errors.size(), 1);

	EXPECT_EQ(result.files[0].path, directory / "a.txt");
	EXPECT_EQ(result.errors[0].path, directory / "loop");
}

TEST_F(SearchDirectory, ReturnsSameResultsForManyThreads)
{
	for (std::int32_t fileCount = 0; fileCount < 50; ++fileCount)
	{
		writeFile(std::format("file{}.txt", fileCount), "cat\n");
	}

	const auto resultSingleThread = searchDirectory(directory, "cat", 1);
	const auto resultMultiThread = searchDirectory(directory, "cat", 8);

	ASSERT_EQ(resultSingleThread.files.size(), 50);
	EXPECT_TRUE(resultSingleThread.errors.empty());

	ASSERT_EQ(resultMultiThread.files.size(), 50);
	EXPECT_TRUE(resultMultiThread.errors.empty());

	EXPECT_EQ(resultSingleThread.files, resultMultiThread.files);
}

TEST_F(SearchDirectory, FindsMatchesInAllBatches)
{
	for (std::int32_t fileIndex = 0; fileIndex < 130; ++fileIndex)
	{
		writeFile(std::format("file{}.txt", fileIndex), "cat\n");
	}

	const auto result = searchDirectory(directory, "cat", 4);

	EXPECT_EQ(result.files.size(), 130);
	EXPECT_TRUE(result.errors.empty());
}

TEST_F(SearchDirectory, KeepsResultsWhenOneFileFails)
{
#ifdef _WIN32
	GTEST_SKIP() << "file permissions work differently on Windows";
#endif

	writeFile("a.txt", "cat\n");
	writeFile("b.txt", "cat\n");
	writeFile("locked.txt", "cat\n");
	std::filesystem::permissions(directory / "locked.txt", std::filesystem::perms::none);

	const auto result = searchDirectory(directory, "cat", 2);

	EXPECT_EQ(result.files.size(), 2);
	ASSERT_EQ(result.errors.size(), 1);
	EXPECT_EQ(result.errors[0].path, directory / "locked.txt");
}

TEST_F(SearchDirectory, IgnoresCaseWhenRequested)
{
	writeFile("file.txt", "Hello World\n");

	const auto result = searchDirectory(directory, "hello", 2, CaseMode::Insensitive);

	ASSERT_EQ(result.files.size(), 1);
	ASSERT_EQ(result.files[0].matches.size(), 1);
	EXPECT_EQ(result.files[0].matches[0].text, "Hello World");
}

TEST_F(SearchDirectory, SearchesOnlyGivenExtensions)
{
	writeFile("a.cpp", "cat\n");
	writeFile("b.hpp", "cat\n");
	writeFile("c.txt", "cat\n");
	writeFile("without_extension", "cat\n");

	auto result = searchDirectory(directory, "cat", 2, CaseMode::Sensitive, {".cpp", ".hpp"});

	ASSERT_EQ(result.files.size(), 2);
	EXPECT_TRUE(result.errors.empty());

	std::ranges::sort(result.files, {}, &FileMatches::path);

	EXPECT_EQ(result.files[0].path, directory / "a.cpp");
	EXPECT_EQ(result.files[1].path, directory / "b.hpp");
}