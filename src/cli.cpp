#include "pargrep/cli.hpp"
#include <CLI/CLI.hpp>
#include <stdexcept>
#include <string>
#include <vector>

namespace pargrep
{
	Options parseArguments(std::span<const char* const> arguments)
	{
		Options options;

		CLI::App app{"Searches for text in files and directories", "pargrep"};
		app.add_option("-j,--threads", options.threadCount, "Number of threads")
			->check(CLI::Range(1, 256));
		app.add_option("PATTERN", options.pattern, "Pattern to search for")->required();
		app.add_option("PATH", options.path, "Path to search in")->required();
		app.add_flag("-i,--ignore-case", options.ignoreCase, "Ignore case when searching");

		try
		{
			std::vector<std::string> reversed(arguments.rbegin(), arguments.rend());
			app.parse(reversed);
		}
		catch (const CLI::CallForHelp&)
		{
			options.helpText = app.help();
			return options;
		}
		catch (const CLI::ParseError& e)
		{
			throw std::invalid_argument(e.what());
		}

		if (options.pattern.empty())
			throw std::invalid_argument("pattern cannot be empty");

		return options;
	}
} // namespace pargrep
