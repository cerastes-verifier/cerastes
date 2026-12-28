constexpr int un() { char a[4]; a[0] = 1; char b[4] = {1, 2, 3, 4}; return __builtin_memcmp(a, b, 4); }
template <int N> struct V;
constexpr int value = un();
V<value> show;
