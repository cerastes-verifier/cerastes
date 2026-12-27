typedef __SIZE_TYPE__ size_t;
enum E { A = 1, B = 2 };
enum class G : unsigned char { R = 31, T = 32 };
struct P { int a; int b; constexpr int sum() const { return a + b; } constexpr P plus(int k) const { return P{ a + k, b }; } };
struct D : P { int c; };
struct R { const char *s; size_t n; };
template<class T, T N> struct D1 { T v; }; template<auto N> struct D2 { int v; }; template<int N> int fi() { return N; }
template<P p> struct D3 { int v; }; template<const char *> struct D4 {};
template<class T, T... N> struct D5 {};
constexpr P cp = { 3, 4 }; constexpr P ca[2] = { { 5, 6 }, { 7, 8 } };
D1<int, 1001> t01; D1<long, 1002> t02; D1<int, (1003)> t03; D1<int, +1004> t04; D1<int, true ? 1005 : 0> t05; D1<E, B> t06; D1<E, (B)> t07; D1<E, true ? B : A> t08; D1<G, G::R> t09; D1<G, true ? G::R : G::T> t10;
D2<1101> t11; D2<(1102)> t12; D2<true ? 1103 : 0> t13; D2<B> t14; D2<true ? A : B> t15; D2<'c'> t16; D2<(char)100> t17; D2<nullptr> t18; D2<true ? nullptr : nullptr> t19; D2<__extension__ 1104> t20;
D3<P{ 1, 2 }> t21; D3<{ 1, 3 }> t22; D3<cp> t23; D3<ca[1]> t24; D3<true ? P{ 9, 9 } : P{ 8, 8 }> t25; D3<P{ 4, 5 }.plus(1)> t26;
D5<int, 1201, true ? 1202 : 0, (1203)> t27;
static int g(int n) { return n + fi<1301>() + fi<(1302)>() + fi<true ? 1303 : 0>(); }
int u01 = P{ 11, 12 }.sum(); int u02 = cp.sum(); int u03 = ca[1].sum(); int u04 = (true ? P{ 13, 14 } : P{ 15, 16 }).sum();
P u05 = ca[1]; P u06 = true ? P{ 17, 18 } : P{ 19, 20 }; P u07 = cp.plus(2); P u08 = ca[sizeof(long) - 7];
const P &u09 = ca[1]; const P &u10 = P{ 21, 22 }; const P &u11 = cp.plus(3); P &&u12 = true ? P{ 23, 24 } : P{ 25, 26 };
int h(int n, const P &r, P v)
{
    int s = h(n, P{ 31, 32 }, P{ 33, 34 }) + h(n, true ? P{ 35, 36 } : P{ 37, 38 }, true ? P{ 39, 40 } : P{ 41, 42 });
    s += h(n, ca[1], ca[0]); s += h(n, cp.plus(4), cp.plus(5)); s += P{ 43, 44 }.sum() + (true ? P{ 45, 46 } : P{ 47, 48 }).sum();
    P w1 = ca[1]; P w2 = cp.plus(6); P w3(ca[sizeof(long) - 7]); P w4{ cp }; P w5 = true ? cp : ca[0]; D w6 = { ca[1], 5 }; D w7 = { { 51, 52 }, 53 }; P w8 = w7;
    v = ca[1]; v = cp; const P w9[2] = { cp, ca[1] }; auto l = [q = ca[1], &r] { return q.a + r.b; };
    P *n1 = new P(ca[1]); P *n2 = new P[2]{ ca[1], { 54, 55 } }; int *n3 = new int[61]; int *n4 = new int[(62)]; int *n5 = new int[true ? 63 : 1]; auto n6 = new int[n][64]; int *n7 = new int['a'](); 
    try { throw P{ 65, 66 }; } catch (...) { throw ca[1]; }
    return true ? ca[1] .a : cp.b;
}
P k1() { return ca[1]; } P k2() { return cp; } P k3() { return true ? P{ 71, 72 } : P{ 73, 74 }; } P k4() { return { 75, 76 }; }
P dflt(P p = ca[1], P q = P{ 77, 78 }, int k = B, int m = 79); int k5() { return dflt().a; }
