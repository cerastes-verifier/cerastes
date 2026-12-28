enum E { A = 1, B = 2 };
enum F : unsigned char { FA = 3, FB = 4 };
typedef __SIZE_TYPE__ size_type;
int g01[_Generic((size_type)0, unsigned long: B, default: A)];
typedef int T02[_Generic((size_type)0, unsigned long: B, default: A)];
struct S03 { int m[_Generic((size_type)0, unsigned long: B, default: A)]; int bf : _Generic((size_type)0, unsigned long: B, default: A); };
enum { E04 = _Generic((size_type)0, unsigned long: B, default: A) };
int v05 = _Generic((size_type)0, unsigned long: B, default: A);
enum E v06 = _Generic((size_type)0, unsigned long: B, default: A);
enum F v07 = _Generic((size_type)0, unsigned long: FB, default: FA);
_Alignas(_Generic((size_type)0, unsigned long: B, default: A)) char c08;
static_assert(_Generic((size_type)0, unsigned long: B, default: A) == 2);
void h09(int p[_Generic((size_type)0, unsigned long: B, default: A)]);
int f(int x)
{
    int a10[_Generic((char (*)[sizeof(long) - 6])0, char (*)[1]: A, default: B)];
    static int a11[_Generic((size_type)0, unsigned long: B, default: A)];
    int (*p12)[_Generic((size_type)0, unsigned long: B, default: A)] = 0;
    int v13 = _Generic((size_type)0, unsigned long: B, default: A);
    enum F v14 = _Generic((size_type)0, unsigned long: FB, default: FA);
    static const int v15 = _Generic((size_type)0, unsigned long: B, default: A);
    switch (x) { case _Generic((size_type)0, unsigned long: B, default: A): return 0; }
    int a16[(_Generic((size_type)0, unsigned long: B, default: A))];
    int a17[_Generic((size_type)0, unsigned long: (B), default: A)];
    return (int)(sizeof a10 / sizeof a10[0]) + (int)sizeof(int[_Generic((size_type)0, unsigned long: B, default: A)]) + (int)sizeof(a11) + (int)sizeof(*p12) + v13 + (int)v14 + v15
           + (int)sizeof(a16) + (int)sizeof(a17) + (int)sizeof((int[_Generic((size_type)0, unsigned long: B, default: A)]){ 0 });
}
