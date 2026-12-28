constexpr int i1[] = {1, 256}, i2[] = {1, 1};
template <int N> struct V;
constexpr int value = __builtin_memcmp(i1, i2, 8);
V<value> show;
