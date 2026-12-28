constexpr wchar_t w7[] = {-1, 0}, w8[] = {1, 0};
template <int N> struct V;
constexpr int value = __builtin_wcscmp(w7, w8);
V<value> show;
