constexpr char o5[] = "xabc", o6[] = "yabc";
template <int N> struct V;
constexpr int value = __builtin_memcmp(o5 + 1, o6 + 1, 5);
V<value> show;
