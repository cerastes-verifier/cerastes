constexpr char16_t c1[] = {0x0100}, c2[] = {0x0001};
template <int N> struct V;
constexpr int value = __builtin_memcmp(c1, c2, 2);
V<value> show;
