#pragma once
#include <string>
#include <string_view>
#include <optional>
#include <regex>

namespace pargrep
{
	enum class CaseMode
	{
		Sensitive,
		Insensitive
	};

	enum class PatternMode
	{
		Text,
		Regex
	};

	class Matcher
	{
	public:
		explicit Matcher(std::string pattern, CaseMode caseMode = CaseMode::Sensitive,
						 PatternMode patternMode = PatternMode::Text);

		[[nodiscard]] bool matches(std::string_view text) const;

	private:
		std::string pattern_;
		CaseMode caseMode_;
		std::optional<std::regex> regex_;
	};
} // namespace pargrep