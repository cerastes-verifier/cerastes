constexpr wchar_t w3[] = {-1, 0}, w4[] = {1, 0};
template <int N> struct V;
constexpr int value = __builtin_memcmp(w3, w4, 4);
V<value> show;
