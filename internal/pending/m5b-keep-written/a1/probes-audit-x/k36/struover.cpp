struct S2 { char c[2]; char d[2]; }; constexpr S2 t3{{1, 2}, {3, 4}}, t4{{1, 2}, {4, 4}};
template <int N> struct V;
constexpr int value = __builtin_memcmp(t3.c, t4.c, 4);
V<value> show;
