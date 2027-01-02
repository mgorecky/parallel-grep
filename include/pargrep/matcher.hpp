#pragma once
#include <string>
#include <string_view>

namespace pargrep
{

	enum class CaseMode
	{
		Sensitive,
		Insensitive
	};

	class Matcher
	{
	public:
		explicit Matcher(std::string pattern, CaseMode caseMode = CaseMode::Sensitive);

		[[nodiscard]] bool matches(std::string_view text) const;

	private:
		std::string pattern_;
		CaseMode caseMode_;
	};
} // namespace pargrep