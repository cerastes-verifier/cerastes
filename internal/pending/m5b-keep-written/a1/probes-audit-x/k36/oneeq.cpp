constexpr char e3 = 1, e4 = 1;
template <int N> struct V;
constexpr int value = __builtin_memcmp(&e3, &e4, 2);
V<value> show;
