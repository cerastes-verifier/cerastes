constexpr int p1 = 0x01000000, p2 = 0x02000000;
template <int N> struct V;
constexpr int value = __builtin_memcmp(&p1, &p2, 3);
V<value> show;
