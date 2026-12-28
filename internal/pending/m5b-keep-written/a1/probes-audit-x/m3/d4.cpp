struct P { int a = 16; long b = 3; }; constexpr int g(P p) { return p.a; }
struct D { P p{}; int q = 1 + 1; constexpr int m() const { return q; } };
int f() { constexpr int x = P{.b = 2}.a + 1; constexpr int y = D{}.m() + 1; constexpr D d{}; constexpr int z = d.m() + d.q + 1; return x + y + z; }
