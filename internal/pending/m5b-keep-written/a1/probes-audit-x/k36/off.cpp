constexpr char o1[] = "xabc", o2[] = "yabd";
template <int N> struct V;
constexpr int value = __builtin_memcmp(o1 + 1, o2 + 1, 3);
V<value> show;
