enum E { A = 1, B = 2, C = 3 };
enum I { I0, I1, I2, I3 };
template<int N> struct S1 { int m1[N == 1 ? B : A]; int b1 : (N == 1 ? B : A); };
template<int N> struct S2 { int m2[(N == 1 ? I2 : I1)]; enum { Q2 = N == 1 ? I2 : I1 }; static const int k2 = N == 1 ? B : A; };
template<class T> struct S3 { int m3[_Generic(T(), int: B, default: A)]; int b3 : _Generic(T(), int: B, default: A); };
template<class T> struct S4 { int m4[__extension__ (sizeof(T) == 4 ? B : A)]; T n4[sizeof(T) == 4 ? I2 : I1]; };
template<int N> int g1(int (&r1)[N == 1 ? B : A]) { return r1[0]; }
template<int N> auto g2(int n) -> int (*)[N == 1 ? B : A] { return 0; }
template<class T> int g3(T n, int (*p3)[sizeof(T) == 4 ? B : A] = 0) { int v3[sizeof(T) == 4 ? B : A] = { 5 }; return v3[0] + n; }
template<int N> using A5 = int[N == 1 ? B : A];
template<int N> constexpr int V6 = N == 1 ? B : A;
template<int N> struct S7 { E e7 = N == 1 ? B : A; int i7 = _Generic(N, int: B, default: A); };
template<int N> int g8(int n) { switch (n) { case N == 1 ? B : A: return 1; } E w8 = N == 1 ? B : A; return n + (N == 1 ? B : A) + (N ? I1 : I2) + (0, B) + (N, B); }
template<class T> int g9(T n) { int *q9 = new int[sizeof(T) == 4 ? B : A]; return q9[0] + n; }
template<E e = (sizeof(long) == 8 ? B : A)> int g10(int n) { return n + e; }
template<int N> int g11(int n) { return n + (N == 1 ? B : A); }
template<> int g11<4>(int n) { return n; }
template<class T> int g12(T n) { return n + _Generic(n, int: I1, default: I2) + _Generic((T*)0, int*: 7, default: 8); }
S1<1> s1; S2<1> s2; S3<int> s3; S4<int> s4; int a1[2]; S7<1> s7;
int f(int n)
{
    A5<1> v20 = { 1, 2 };
    return g1<1>(a1) + (g2<1>(n) != 0) + g3(n) + v20[0] + V6<1> + S2<1>::Q2 + S2<1>::k2 + s7.e7 + s7.i7 + g8<1>(n) + g9(n) + g10(n) + g11<1>(n) + g12(n);
}
