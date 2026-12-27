
template <int N> struct V;
constexpr int value = __builtin_memcmp("abc", "abd", 2);
V<value> show;
