#include <string_view>
constexpr wchar_t a[] = {-1, 0}, b[] = {1, 0};
constexpr int v = std::wstring_view(a).compare(std::wstring_view(b));
template <int> struct V; V<(v > 0) - (v < 0)> s;
