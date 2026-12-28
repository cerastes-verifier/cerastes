
template <int N> struct V;
constexpr int value = __builtin_memcmp("\x01", "\xff", 1);
V<value> show;
