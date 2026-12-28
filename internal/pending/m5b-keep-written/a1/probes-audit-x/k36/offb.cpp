constexpr char o3[] = "xabc", o4[] = "yabd";
template <int N> struct V;
constexpr int value = __builtin_memcmp(o3 + 1, o4 + 1, 9);
V<value> show;
