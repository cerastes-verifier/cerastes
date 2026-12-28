enum { W = 2 * 8 };
template <int N> struct AA { static constexpr int v = N; };
int f3() { constexpr int k = 3; enum { L = [=] { return k * 2 + W; }(), M = [k = k + W](auto q) { return k + (int)q; }(1L) }; constexpr int x = L + M; int a[M + 2]; return x + (int)sizeof(a) + AA<M + 3>::v; }
