extern "C" int printf(const char*, ...);
enum { W = 2 * 8 };
int gi = 5; static int gs = 6; constexpr int gc = W + 1;
template <int N> struct AA { static constexpr int v = N; };
// file-scope constants whose expression holds a lambda of every capture form, named from functions
constexpr int d1(int q = [] { return W * 2; }()) { return q; }
constexpr int d2(int q = [z = W + 1] { return z * 2; }()) { return q; }
constexpr int d3(int q = [](int p) { return [p] { return p + W; }(); }(3)) { return q; }
constexpr int d4(int q = [](int p) { auto in = [&p, r = p + W](auto t) { return [=] { return p + r + (int)t; }(); }; return in(1L); }(3)) { return q; }
struct M { int a = 3; int b = [this] { return a + W; }(); int e = [=, this](int k = W) { return a + k; }(); constexpr int get(long l = W) const { return a + b + e + (int)l; } };
enum { L0 = [] { return W + 7; }(), L1 = [u = W * 3] { return u; }() };
template <class... T> constexpr int pk(T... t) { return [... x = t] { return (x + ... + W); }(); }
constexpr int d5(int q = pk(1, 2, W)) { return q; }
int f1(int n) { constexpr int x = d1() + d2() + d3() + d4() + d5() + L0 + L1; int a[d4() + W]; switch (n) { case d3() + 100: return 1; case L1 + L0 + 500: return 2; } return x + (int)sizeof(a) + AA<d2() + L1>::v + n; }
int f2() { M m{}; constexpr int x = L1 + d5(); int a[d5() + W]; return x + m.get() + (int)sizeof(a); }
int f3(int n) { constexpr int k = 3; auto l = [k, n, &gr = gi](int q = L0 + W) { constexpr int j = L1 + W; int a[j + k]; return [&, j2 = j + W] { return j2 + n + gr + (int)sizeof(a); }() + q; }; return l() + l(2); }
struct N { int v; int mf() { auto l = [this, w = W + 1](int q = d3() + W) { constexpr int x = d4() + W; return v + w + q + x; }; auto [a, b] = AA2{v, W}; auto m = [a, &b] { constexpr int z = d2() + L0; return a + b + z; }; return l() + m(); } struct AA2 { int p, q; }; };
template <class T> int f4(T t) { constexpr T k = W; enum { TL = [u = (int)k * 2] { return u + W; }() }; constexpr int x = TL + d4() + 1; int a[TL + W]; auto l = [=]<int I>() { return I + (int)t + TL; }; return x + (int)sizeof(a) + l.template operator()<TL + d3()>(); }
int main() { printf("%d %d %d %d %d %d\n", f1(1), f2(), f3(4), N{4}.mf(), f4(1), f4(2L)); }
