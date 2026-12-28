template<int N> struct S { int a[N]; };
template<class T> struct X { T t; };
template<int N> int g() { return N; }
S<5> a;
X<int[7]> xa;
int k = g<9>();
int f()
{
    S<sizeof(long) - 3> b;
    X<int[sizeof(long) - 1]> xb;
    return (int)(sizeof(b.a) / sizeof(int)) + (int)sizeof(xb) + g<sizeof(long) + 1>();
}
