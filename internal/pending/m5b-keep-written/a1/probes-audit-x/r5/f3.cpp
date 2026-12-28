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
int f3(int n) { constexpr int k = 3; auto l = [k, n, &gr = gi](int q = L0 + W) { constexpr int j = L1 + W; int a[j + k]; return [&, j2 = j + W] { return j2 + n + gr + (int)sizeof(a); }() + q; }; return l() + l(2); }
