#include "pargrep/matcher.hpp"
#include <cctype>
#include <utility>
#include <string_view>
#include <string>
#include <ranges>
#include <algorithm>
#include <stdexcept>
#include <format>

namespace pargrep
{
	static char toLower(char c)
	{
		return static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
	}

	Matcher::Matcher(std::string pattern, CaseMode caseMode, PatternMode patternMode)
		: pattern_(std::move(pattern)), caseMode_(caseMode)
	{
		if (patternMode == PatternMode::Text)
			return;

		auto flags = std::regex_constants::ECMAScript;
		if (caseMode_ == CaseMode::Insensitive)
			flags |= std::regex_constants::icase;

		try
		{
			regex_.emplace(pattern_, flags);
		}
		catch (const std::regex_error& e)
		{
			throw std::invalid_argument(std::format("invalid regular expression: {}", e.what()));
		}
	}

	bool Matcher::matches(std::string_view text) const
	{
		if (regex_)
			return std::regex_search(text.begin(), text.end(), *regex_);

		if (caseMode_ == CaseMode::Sensitive)
			return text.contains(pattern_);

		return std::ranges::contains_subrange(text | std::views::transform(toLower),
											  pattern_ | std::views::transform(toLower));
	}
} // namespace pargrep