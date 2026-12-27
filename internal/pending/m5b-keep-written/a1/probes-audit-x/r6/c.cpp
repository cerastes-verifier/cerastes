enum { W = 2 * 8 };
template <int N> struct AA { static constexpr int v = N; };
enum { L0 = [] { return W + 7; }(), L1 = [u = W * 3] { return u; }(), L2 = [](int q) { return q; }(W) };
constexpr int d2(int q = [z = W + 1] { return z * 2; }()) { return q; }
int g(int n) { switch (n) { case L0 + 500: return 1; case L1 + 600: return 2; case L2 + 700: return 3; case d2() + 800: return 4; case W + 900: return 5; } return AA<L0 + 1>::v + AA<L1 + 2>::v + AA<L2 + 3>::v + AA<d2() + 4>::v + AA<W + 5>::v; }
