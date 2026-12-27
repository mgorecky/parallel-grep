#include "pargrep/search.hpp"

namespace pargrep
{
bool containsText(std::string_view line, std::string_view pattern)
{
	return line.contains(pattern);
}
} // namespace pargrep