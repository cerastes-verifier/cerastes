constexpr char e1 = 1, e2 = 2;
template <int N> struct V;
constexpr int value = __builtin_memcmp(&e1, &e2, 2);
V<value> show;
