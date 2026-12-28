constexpr char m1[2][2] = {{1, 2}, {3, 4}}, m2[2][2] = {{1, 2}, {3, 5}};
template <int N> struct V;
constexpr int value = __builtin_memcmp(m1, m2, 4);
V<value> show;
