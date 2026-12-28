extern "C" int printf(const char*, ...);
enum { V = 5 }; enum { W = 2 * 8 };
template <int N, int M = N + W> constexpr int callee(int q = M + W) { int a[N + W] = {}; constexpr int z = M + N * W + 1; auto in = [](auto t, int d = N + W) { constexpr int y = N * W + 2; int b[y + M] = {}; return (int)sizeof(b) + d + (int)t; }; return q + (int)sizeof(a) + z + in(1); }
template <class T> struct Q { template <int N> static constexpr int g(T t = N + W) { constexpr int r = callee<N + W>() + W; int a[r > 0 ? W + 1 : N]; return (int)t + r + (int)sizeof(a); } static constexpr T sm = W + 1; static inline int si = callee<W * 3>(); T nm = W * 2; };
template <int N> constexpr int vt = N * W + 1;
template <int N> inline int vt2 = callee<N + W>() + vt<N>;
int f1() { auto l = [](auto x) { constexpr int k = 3; int s = callee<k + W>(); s += [&]<int M>() { constexpr int kk = M + W; return callee<M + k + W>() + callee<kk + W>(); }.template operator()<k + W>(); return s + (int)x; }; return l(1) + l('a'); }
int f2() { constexpr int k = 4; struct L { static int n(int q = W + 1) { constexpr int j = W + 7; int a[j + W]; return q + (int)sizeof(a) + callee<j + W>(); } int f = W * 5; }; return L::n() + L{}.f + Q<long>::g<k + W>() + (int)Q<int>::sm + Q<int>::si + Q<short>{}.nm + vt<k + W> + vt2<k * W>; }
template <class T> int f3(T t) { static constexpr T s = W + 2; constexpr T k = s * 2 + W; int a[k + W]; int r = callee<(int)k + W>() + callee<(int)s + W>(); if constexpr (k + W > 10) { enum { LE = (int)k + W, LF }; r += LE + LF * W; int b[LE + W]; r += (int)sizeof(b); } switch ((int)t) { case (int)k + W + 1: return 1; } return r + (int)sizeof(a); }
template <int... Is> int f4() { int s = 0; ((s += callee<Is + W>()), ...); int a[] = {(Is + W)...}; return s + (int)sizeof(a) + a[0] + (0 + ... + (Is * W)); }
namespace { constexpr int gg = [] { constexpr int k = W + 1; int a[k + W] = {}; return callee<k + W>() + (int)sizeof(a); }(); }
int f5(int n = [] { constexpr int k = W + 1; return callee<k + W>(); }()) { return n + gg; }
struct Lit { char c[4]; constexpr Lit(const char (&s)[4]) : c{s[0], s[1], s[2], 0} {} }; template <Lit L> constexpr int lt() { return L.c[0] + W; }
int f6() { constexpr int k = lt<"abc">() + W; int a[lt<"xyz">() + k]; constexpr double d = W * 1.5 + k; constexpr const char* p = &"hello"[W - 15]; constexpr bool b = W + 1 > k || !W; return (int)sizeof(a) + (int)d + p[0] + b; }
int f7() { try { constexpr long long big = (long long)W << 33; constexpr unsigned u = ~(unsigned)W; throw W + (int)(big >> 33) + (int)(u & 7); } catch (int e) { return e + (W ? W + 1 : 2); } }
int main() { printf("%d %d %d %d %d %d %d %d\n", f1(), f2(), f3(2), f3(3L), f4<1, 2, 3 + W>(), f5(), f6(), f7()); }
