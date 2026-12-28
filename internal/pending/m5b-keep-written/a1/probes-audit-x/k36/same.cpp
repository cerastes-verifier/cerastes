constexpr char q1[] = "abc";
template <int N> struct V;
constexpr int value = __builtin_memcmp(q1, q1, 3);
V<value> show;
