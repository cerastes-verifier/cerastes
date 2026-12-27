enum E { A = 1, B = 2 };
template<E e> struct TE { };
template<int n> struct TI { };
struct S { int bf : _Generic(0, int: B, default: A); int m[_Generic(0, int: B, default: A)]; };
int f(int x)
{
    int a[_Generic(0, int: B, default: A)];
    E e = _Generic(0, int: B, default: A);
    constexpr E ce = _Generic(0, int: B, default: A);
    switch (x) { case _Generic(0, int: B, default: A): return 0; }
    static_assert(_Generic(0, int: B, default: A) == B);
    return (int)sizeof(a) + (int)e + (int)ce;
}
