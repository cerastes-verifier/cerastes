enum E { A = 1, B = 2, C = 3 };
#define SEL _Generic(n, int: B, default: A)
#define SEQ _Generic(0, int: B, default: A)
int g(int);
int f(int n)
{
    int r = n + __real__ SEL;
    r += n + __real__ (1 ? B : C);
    r += n + (0, SEL);
    r += n + (SEL ?: C);
    r += n + +SEL;
    r += n + (enum E)SEL;
    r += n + ({ SEL; });
    r += g(__real__ SEL) + g((SEL)) + g(__extension__ (SEL));
    r += n + _Generic(n, int: __real__ B, default: A);
    r += n + _Generic(n, int: __extension__ B, default: A);
    r += n + __extension__ __real__ SEL;
    r += n + __real__ __extension__ B;
    r += n + __builtin_choose_expr(1, SEL, C);
    r += n + (n ? SEL : C);
    r += n + (SEL == B ? A : C);
    r += n + (SEL && 1);
    int b1[__real__ SEQ]; int b2[__real__ (1 ? B : C)]; int b3[(0, SEQ)]; int b4[SEQ ?: C]; int b5[__real__ __extension__ B]; int b6[__real__ __real__ SEQ];
    r += (int)sizeof(b1) + (int)sizeof(b2) + (int)sizeof(b3) + (int)sizeof(b4) + (int)sizeof(b5) + (int)sizeof(b6);
    switch (n) { case __real__ SEQ: return 1; }
    enum E e = __real__ SEL;
    return r + e;
}
struct S { unsigned b7 : __real__ SEQ; int m8[__real__ SEQ]; };
enum { Q9 = __real__ SEQ };
int v10 = __real__ SEQ;
int v11 = __real__ 5; int v12[__real__ 6]; int v13[__imag__ 6 + 7];
