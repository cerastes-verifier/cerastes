
template <int N> struct V;
constexpr int value = __builtin_strncmp("ab\xff", "ab\x01", 3);
V<value> show;
