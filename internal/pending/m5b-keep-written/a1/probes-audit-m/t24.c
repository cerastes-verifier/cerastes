enum E { A = 7051, B = 7052, C = 7053 };
int f(void)
{
    int a1[__generic(1.0f,,, 7041, 7042, 7043,,,)];
    int a2[__generic(1.0,,, A, B, C,,,)];
    int a3[__generic(__builtin_choose_expr(sizeof(long) == 8, 1.0L, 1.0f),,, 7061, 7062, 7063,,,)];
    static int a4[__generic(1.0f,,, 7071, 7072, 7073,,,)];
    int a5[7081];
    int a6[(7082)];
    int a7[1 ? 7083 : 1];
    int (*p8)[__generic(1.0f,,, 7091, 7092, 7093,,,)] = 0;
    return (int)sizeof(a1) + (int)sizeof(a2) + (int)sizeof(a3) + (int)sizeof(a4) + (int)sizeof(a5) + (int)sizeof(a6) + (int)sizeof(a7) + (int)sizeof(*p8)
         + (int)sizeof(int[__generic(1.0f,,, 7101, 7102, 7103,,,)]);
}
void g(int n, int b[__generic(1.0f,,, 7111, 7112, 7113,,,)]);
