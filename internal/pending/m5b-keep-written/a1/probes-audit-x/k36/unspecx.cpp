constexpr int un2() { char a[4]; char b[4] = {}; return __builtin_memcmp(a, b, 4); }
template <int N> struct V;
constexpr int value = un2();
V<value> show;
