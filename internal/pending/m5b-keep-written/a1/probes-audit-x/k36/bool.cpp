constexpr bool b1[] = {true}, b2[] = {false};
template <int N> struct V;
constexpr int value = __builtin_memcmp(b1, b2, 1);
V<value> show;
