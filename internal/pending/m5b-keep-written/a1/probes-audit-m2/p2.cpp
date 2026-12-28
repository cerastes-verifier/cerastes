enum E { A = 1, B = 2, C = 3 };
enum I { I0, I1, I2 };
enum class G : unsigned char { R = 31, T = 32 };
struct M { enum { K = 10 }; static const int N = 11; int m[4]; E e; };
int g(int); int ge(E); int gg(G);
constexpr E id(E e) { return e; }
constexpr E ce = B;
constexpr E ca[2] = { A, B };
constexpr M cm = { {0}, C };
template<class T> int t1(T n) { return n + _Generic(n, int: B, default: A); }
template<class T> int t2() { int a[_Generic(T(), int: B, default: A)]; return (int)sizeof(a) + _Generic(T(), int: C, default: A); }
template<int N> int t3() { return g(N == 1 ? B : A) + g(_Generic(N, int: B, default: A)) + g(__extension__ B) + g((B)); }
template<E e> int t4(int n) { return n + e + g(e) + g((e)) + g(+e); }
template<int N> struct TS { int bf : _Generic(N, int: C, default: A); int m[_Generic(N, int: B, default: A)]; enum { Q = _Generic(N, int: B, default: A) }; };
int f(int n, E v, M s, M *p)
{
    int r = 0;
    r += n + B;
    r += n + (B);
    r += n + ((B));
    r += n + __extension__ (B);
    r += n + (__extension__ B);
    r += n + (0, B);
    r += n + (B ?: C);
    r += n + (n ? B : C);
    r += n + (1 ? B : C);
    r += n + static_cast<E>(B);
    r += n + E(B);
    r += n + E{B};
    r += n + (E)(1 ? B : C);
    r += n + __real__ B;
    r += n + __builtin_expect(B, 1);
    r += n + ({ B; });
    r += n + s.K;
    r += n + p->K;
    r += n + M::K;
    r += n + id(B);
    r += n + ce;
    r += n + ca[1];
    r += n + cm.e;
    r += n + [] { return B; }();
    r += n + _Generic(n, int: I1, default: I2);
    r += n + I1;
    r += n + (int)G::R;
    r += g(_Generic(n, int: B, default: A));
    r += ge(_Generic(n, int: B, default: A));
    r += ge(B);
    r += ge((B));
    r += ge(__extension__ B);
    r += ge(+B == 2 ? B : C);
    r += gg(_Generic(n, int: G::R, default: G::T));
    r += gg((G::R));
    r += v == _Generic(n, int: B, default: A);
    r += v == (B);
    r += v == B;
    r += s.m[_Generic(n, int: B, default: A)];
    r += s.m[B];
    r += s.m[(B)];
    r += n + *&ce;
    r += n + __builtin_bit_cast(E, B);
    r += n + sizeof(int[_Generic(n, int: B, default: A)]);
    r += n + const_cast<const E&>(ce);
    r += n + (void(), B);
    r += n + (g(1), B);
    r += n << _Generic(n, int: B, default: A);
    r += n + !B;
    r += _Generic(n, int: B, default: A) ? 1 : 2;
    r += t1(n) + t2<int>() + t2<long>() + t3<1>() + t3<2>() + t4<B>(n) + (int)sizeof(TS<3>) + TS<3>::Q;
    int *q = new int[_Generic(n, int: B, default: A)];
    auto q2 = new int[n][_Generic(n, int: B, default: A)];
    v = _Generic(n, int: B, default: A);
    E w{_Generic(n, int: B, default: A)};
    E x(_Generic(n, int: B, default: A));
    E y[2] = { _Generic(n, int: B, default: A), (B) };
    M z = { {_Generic(n, int: B, default: A)}, _Generic(n, int: B, default: A) };
    if (_Generic(n, int: B, default: A)) r++;
    while (__extension__ I0) r++;
    return _Generic(n, int: B, default: A);
}
struct Z { E e = _Generic(0, int: B, default: A); int bf : 3 = _Generic(0, int: B, default: A); };
int dflt(E e = _Generic(0, int: B, default: A), int k = _Generic(0, int: B, default: A));
int h() { Z z; return dflt() + z.e; }
