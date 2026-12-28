
template <int N> struct V;
constexpr int value = __builtin_memcmp("ab", "ac", (__SIZE_TYPE__)-1);
V<value> show;
