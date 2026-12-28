
template <int N> struct V;
constexpr int value = __builtin_memcmp("a\0b", "a\0c", 4);
V<value> show;
