struct S { char c[3]; int i; }; constexpr S t1{"ab", 1}, t2{"ac", 1};
template <int N> struct V;
constexpr int value = __builtin_memcmp(t1.c, t2.c, 3);
V<value> show;
