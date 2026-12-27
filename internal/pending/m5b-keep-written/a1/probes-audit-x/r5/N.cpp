extern "C" int printf(const char*, ...);
enum { W = 2 * 8 };
int gi = 5; static int gs = 6; constexpr int gc = W + 1;
template <int N> struct AA { static constexpr int v = N; };
constexpr int d1(int q = [] { return W * 2; }()) { return q; }
constexpr int d2(int q = [z = W + 1] { return z * 2; }()) { return q; }
constexpr int d3(int q = [](int p) { return [p] { return p + W; }(); }(3)) { return q; }
constexpr int d4(int q = [](int p) { auto in = [&p, r = p + W](auto t) { return [=] { return p + r + (int)t; }(); }; return in(1L); }(3)) { return q; }
struct M { int a = 3; int b = [this] { return a + W; }(); int e = [=, this](int k = W) { return a + k; }(); constexpr int get(long l = W) const { return a + b + e + (int)l; } };
enum { L0 = [] { return W + 7; }(), L1 = [u = W * 3] { return u; }() };
template <class... T> constexpr int pk(T... t) { return [... x = t] { return (x + ... + W); }(); }
constexpr int d5(int q = pk(1, 2, W)) { return q; }
struct N { int v; int mf() { auto l = [this, w = W + 1](int q = d3() + W) { constexpr int x = d4() + W; return v + w + q + x; }; auto [a, b] = AA2{v, W}; auto m = [a, &b] { constexpr int z = d2() + L0; return a + b + z; }; return l() + m(); } struct AA2 { int p, q; }; };
