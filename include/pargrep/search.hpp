#pragma once
#include <string_view>

namespace pargrep
{
[[nodiscard]] bool containsText(std::string_view line, std::string_view pattern);
}
