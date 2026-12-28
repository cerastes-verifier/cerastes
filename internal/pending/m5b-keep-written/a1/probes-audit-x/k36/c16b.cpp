constexpr char16_t c3[] = {0xff00, 1}, c4[] = {0xff00, 0x100};
template <int N> struct V;
constexpr int value = __builtin_memcmp(c3, c4, 4);
V<value> show;
