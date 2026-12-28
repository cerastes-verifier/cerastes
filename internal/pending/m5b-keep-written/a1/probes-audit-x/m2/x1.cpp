extern "C" int printf(const char*, ...);
enum { V = 5 }; enum { W = 2 * 8 };
struct P { int a, b; constexpr bool operator==(const P&) const = default; };
template <P p> struct CN { static constexpr int v = p.a + p.b; enum { e = p.a * 2 }; template <int M = p.b + W> static constexpr int g(long q = M + W) { int z[M + 1] = {}; return (int)q + (int)sizeof(z); } };
template <int N, long M = N + W> constexpr auto hh(int q = N + W, long r = M * W) { int a[N + W + 1] = {}; switch (q) { case N + W + 2: return 7; case M + 1000: return 8; } constexpr int x = N * W + 3; enum { E = x + W }; return q + (int)sizeof(a) + (int)r + E + CN<P{N + W, W}>::v; }
template <const char* S> struct Str { static constexpr int v = S[0] + W; };
constexpr char gs[] = "abc";
int f1() { constexpr int k = 3; constexpr int z = hh<k + W>(); return z + CN<P{W, k}>::v + CN<P{k + W, W * 2}>::e; }
int f2() { static constexpr int s = 3; constexpr int z = hh<s + W>() + CN<P{s * W, W}>::g(); return z + CN<P{s + 1, W}>::g<s + W>(); }
int f3() { static constexpr char ls[] = "xyz"; constexpr int z = Str<ls>::v + W + Str<gs>::v; return z; }
consteval int ce(int n, long q = W + 1) { return n + (int)q; }
int f4() { constexpr int k = 2; int a[ce(k) + W]; return ce(W) + ce(k + W) + (int)sizeof(a) + hh<ce(k + W)>(); }
template <class T> constexpr int rec(T n, long q = W) { if constexpr (sizeof(T) > W) return 1; else return n <= 0 ? (int)q : rec(n - 1, q + W); }
int f5() { constexpr int x = rec(W) + 1; auto g = []<int N>(int (&r)[N], long q = W + 1) { constexpr int y = N + W + 1; int b[y]; return y + (int)q + (int)sizeof(b); }; int c[x % 7 + W]; return g(c) + x; }
struct Out { template <int N = W + 1> struct In { int m[N + W]; static constexpr int c = N + W; int h(int q = c + W) const { return q; } }; static int s(int q = In<>::c + W) { return q; } };
int f6() { struct L { enum { a = 3 * W }; static constexpr int m(long q = a + W) { return (int)q; } }; constexpr int x = L::m() + L::a; int z[L::m()]; return x + (int)sizeof(z) + Out::s() + Out::In<L::a>{}.h() + hh<L::a>(); }
template <class... Ts> int pk(Ts... ts) { constexpr int n = sizeof...(ts) + W; int a[sizeof...(ts) + W]; return n + (int)sizeof(a) + (0 + ... + hh<sizeof(Ts) + W>()); }
int f7() { return pk(1, 2L, 'c'); }
template <int N> concept Big = (N + W > 20); template <int N> requires Big<N + W> int cc() { return N; }
int f8() { constexpr int k = 9; return cc<k + W>() + (Big<k + W> ? 1 : 2); }
int f9(int n) { constexpr int k = 9; int v[n + W]; int (*p)[k + W] = nullptr; auto [a, b] = P{k + W, W}; return a + b + (int)sizeof(v) + (int)sizeof(*p); }
int main() { printf("%d %d %d %d %d %d %d %d %d\n", f1(), f2(), f3(), f4(), f5(), f6(), f7(), f8(), f9(3)); }
