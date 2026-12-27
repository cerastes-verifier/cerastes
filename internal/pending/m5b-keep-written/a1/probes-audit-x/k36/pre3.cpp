
template <int N> struct V;
constexpr int value = __builtin_memcmp("abc", "abd", 3);
V<value> show;
