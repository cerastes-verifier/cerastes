enum class EB : unsigned char { x = 200, y = 3 }; constexpr EB g1[] = {EB::x}, g2[] = {EB::y};
template <int N> struct V;
constexpr int value = __builtin_memcmp(g1, g2, 1);
V<value> show;
