constexpr signed char s1[] = {-1, 2}, s2[] = {1, 2};
template <int N> struct V;
constexpr int value = __builtin_memcmp(s1, s2, 2);
V<value> show;
