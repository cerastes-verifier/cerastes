constexpr wchar_t w5[] = {-1, 0}, w6[] = {1, 0};
template <int N> struct V;
constexpr int value = __builtin_wmemcmp(w5, w6, 1);
V<value> show;
