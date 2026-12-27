#include <string_view>
constexpr char big[300000] {};
static_assert(std::string_view(big, 300000).find((char)1) == std::string_view::npos);
