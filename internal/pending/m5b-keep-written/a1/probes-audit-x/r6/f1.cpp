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
int f1(int n) { constexpr int x = d1() + d2() + d3() + d4() + d5() + L0 + L1; int a[d4() + W]; switch (n) { case d3() + 100: return 1; case L1 + L0 + 500: return 2; } return x + (int)sizeof(a) + AA<d2() + L1>::v + n; }
