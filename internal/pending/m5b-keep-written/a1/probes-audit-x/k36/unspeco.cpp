constexpr int un3() { int a[2]; a[0] = 7; int b[2] = {7, 7}; return __builtin_memcmp(a, b, 4); }
template <int N> struct V;
constexpr int value = un3();
V<value> show;
