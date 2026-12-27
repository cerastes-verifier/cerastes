constexpr short h1[] = {1, 2}; constexpr int w1 = 0x00020001;
template <int N> struct V;
constexpr int value = __builtin_memcmp(h1, &w1, 4);
V<value> show;
