enum { W = 2 * 8 };
template <int N> struct AA { static constexpr int v = N; };
int f2() { static constexpr int s = 3; enum { L = [] { return s * 2 + W; }() }; constexpr int x = L + 1; int a[L + 2]; return x + (int)sizeof(a) + AA<L + 3>::v; }
