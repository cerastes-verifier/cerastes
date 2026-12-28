constexpr char q2[] = "abc";
template <int N> struct V;
constexpr int value = __builtin_memcmp(q2, q2, 99);
V<value> show;
