enum { W = 2 * 8 };
template <int N> struct AA { static constexpr int v = N; };
int g() { constexpr int k = 3; constexpr int x = [&k](int q = W) { return q * 2 + W; }() + W; switch (x) { case [=] { return k + W; }() + W: return 1; } return AA<[k] { return k + W; }() + W>::v; }
