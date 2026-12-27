constexpr int n1 = -1, n2 = 1;
template <int N> struct V;
constexpr int value = __builtin_memcmp(&n1, &n2, 4);
V<value> show;
