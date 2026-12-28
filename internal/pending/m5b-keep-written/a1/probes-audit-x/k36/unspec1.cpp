constexpr int un1() { char a[4]; a[0] = 1; char b[4] = {2, 2, 3, 4}; return __builtin_memcmp(a, b, 4); }
template <int N> struct V;
constexpr int value = un1();
V<value> show;
