enum { W = 2 * 8 };
template <int N> struct AA { static constexpr int v = N; };
int f1() { constexpr int k = 3; enum { L = [k] { return k * 2 + W; }() }; constexpr int x = L + 1; int a[L + 2]; switch (x) { case L + 1: return (int)sizeof(a) + AA<L + 3>::v; } return 0; }
