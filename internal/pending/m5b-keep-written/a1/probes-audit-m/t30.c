enum E { A = 1, B = 2 };
enum F : unsigned char { FA = 3, FB = 4 };
void f(void)
{
    int b00[(unsigned char)A + 300];
    int b01[(long)B];
    int b02[A + 0];
    int b03[~~B];
    int b04[(int)B];
    int b05[(enum E)B];
    int b06[__builtin_expect(B, 1)];
    int b07[(int){B}];
    int b08[__real__ B];
    int b09[({ B; })];
    int b10[(enum F)FB];
    int b11[(unsigned char)FB];
    int b12[FB + 0];
    int b13[_Generic(0, int: (int)B, default: A)];
    int b14[_Generic(0, int: +B, default: A)];
    int b15[_Generic(0, int: _Generic(0, int: B, default: A), default: A)];
    int b16[__extension__ _Generic(0, int: B, default: A)];
    int b17[(_Generic(0, int: B, default: A))];
    int b18[_Generic(0, int: B, default: A) + 0];
    int b19[1 ? _Generic(0, int: B, default: A) : 1];
    int b20[__builtin_choose_expr(1, _Generic(0, int: B, default: A), A)];
}
