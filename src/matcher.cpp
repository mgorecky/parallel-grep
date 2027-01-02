#include "pargrep/matcher.hpp"
#include <cctype>
#include <utility>
#include <string_view>
#include <string>
#include <ranges>
#include <algorithm>

namespace pargrep
{
	static char toLower(char c)
	{
		return static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
	}

	Matcher::Matcher(std::string pattern, CaseMode caseMode)
		: pattern_(std::move(pattern)), caseMode_(caseMode)
	{
	}

	bool Matcher::matches(std::string_view text) const
	{
		if (caseMode_ == CaseMode::Sensitive)
			return text.contains(pattern_);

		return std::ranges::contains_subrange(text | std::views::transform(toLower),
											  pattern_ | std::views::transform(toLower));
	}
} // namespace pargrep