enum E { A = 1, B = 2, C = 3 };
enum I { I0, I1, I2 };
struct P { int a; int b; };
struct Q { struct P p; int c; };
struct Q q1 = { __builtin_choose_expr(sizeof(long) == 8, (struct P){ 8, 9 }, (struct P){ 10, 11 }), 12 };
struct Q q2 = { _Generic(0, int: (struct P){ 13, 14 }, default: (struct P){ 15, 16 }), 17 };
struct Q q3 = { __extension__ (struct P){ 18, 19 }, 20 };
struct P q4 = _Generic(0, int: (struct P){ 21, 22 }, default: (struct P){ 23, 24 });
int a01[I1 ? I2 : I1]; int a02[(I2)]; int a03[__extension__ I2]; int a04[_Generic(0, int: I2, default: I1)]; int a05[+I2];
static const enum I c07 = _Generic(0, int: I2, default: I1); static const int c08 = B; static const int c09 = (B); int a10[c07]; int a11[c08];
enum X { X0 = _Generic(0, int: B, default: A), X1, X2 = (B), X3 = B, X4, X5 = __extension__ I1 };
enum Y : long { Y0 = _Generic(0, int: B, default: A), Y1 = 5, Y2 = B, Y3 = I2 };
int a12[X0]; int a13[X1]; int a14[X5];
int a15[4] = { [B] = 7, [_Generic(0, int: A, default: B)] = 8 };
_Alignas(_Generic(0, int: 16, default: 8)) char c16; __attribute__((aligned(16))) char c17;
struct BF { unsigned x : I2; unsigned y : _Generic(0, int: I2, default: I1); unsigned z : (B); };
int f(int n)
{
    int v1 = n + __extension__ (I2); int v2 = n + _Generic(n, int: I2, default: I1); int v3 = n + (0, I2); int v4 = n + +I2; int v5 = n + I2; int v6 = n + (I2);
    int w1[_Generic(n, int: I2, default: I1)]; int w2[__extension__ I2]; int w3[+I2]; int w4[(0, I2)]; int w5[I2]; int w6[__real__ I2]; int w7[(n, I2)];
    switch (n) { case I2: return 1; case 30 ... 32: return 2; case _Generic(n, int: I0, default: I1): return 3; }
    enum I e1 = I2; enum I e2 = (I2); enum I e3 = __extension__ I2; enum I e4 = I2 ? I2 : I1;
    return (enum I)I2 + ({ I2; }) + (int){ I2 } + (n ? I1 : I2) + sizeof(int[I2]) + sizeof(int[_Generic(n, int: I2, default: I1)]) + __builtin_choose_expr(1, I2, I1) + __builtin_expect(I2, 1);
}
