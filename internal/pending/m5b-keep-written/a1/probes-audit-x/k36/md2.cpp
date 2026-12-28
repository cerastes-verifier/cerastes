constexpr char m3[2][2] = {{1, 2}, {3, 4}}, m4[2][2] = {{1, 2}, {3, 5}};
template <int N> struct V;
constexpr int value = __builtin_memcmp(m3[0], m4[0], 4);
V<value> show;
