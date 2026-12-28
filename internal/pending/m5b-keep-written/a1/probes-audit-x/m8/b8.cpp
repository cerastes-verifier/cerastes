enum { W = 2 * 8 };
template <int N> struct AA { static constexpr int v = N; };
constexpr int h(int v = [](int q = W) { return q * W; }(), long w = W) { return v + (int)w; } int g() { constexpr int x = h() + 1; int a[h() + W]; switch (x) { case h() + W: return 1; } return x + (int)sizeof(a) + AA<h()>::v; }
