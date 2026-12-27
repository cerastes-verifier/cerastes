enum E { A = 7051, B = 7052, C = 7053 };
struct S { int x; int y; };
char s1[] = "abc";
char s2[8] = "abcd";
const char *p3 = __generic(1.0,,, "ghi", "jk", "l",,,);
int a4[2] = {1,2};
struct S s5 = __generic(1.0f,,, ((struct S){11, 12}), ((struct S){13, 14}), ((struct S){15, 16}),,,);
int c6 = "mnop"[__generic(1.0,,, 1, 2, 3,,,)];
void use(const char *);
int g(int);
int f(int n)
{
    const char *p7 = __generic(1.0,,, "gqi", "jqk", "ql",,,);
    use(__generic(1.0f,,, "u1", "u2", "u3",,,));
    char s8[] = __generic(1.0,,, "v1", "v2", "v3",,,);
    struct S s9 = __generic(1.0f,,, ((struct S){21, 22}), ((struct S){23, 24}), ((struct S){25, 26}),,,);
    int a10[2] = __generic(1.0f,,, ((int[2]){31, 32}), ((int[2]){33, 34}), ((int[2]){35, 36}),,,);
    g(__generic(1.0,,, A, B, C,,,));
    g(__generic(1.0,,, 41, 42, 43,,,));
    int v11 = n + __generic(1.0,,, A, B, C,,,);
    int v12 = n + __generic(1.0,,, 51, 52, 53,,,);
    switch (n) { case __generic(1.0,,, A, B, C,,,): return 1; case __generic(1.0,,, 61, 62, 63,,,): return 2; }
    int v13 = s8[__generic(1.0,,, 1, 2, 3,,,)];
    return __generic(1.0,,, (int){}, 1, 2,,,) + (int)sizeof(__generic(1.0,,, "abc", "de", "f",,,)) + v11 + v12 + v13 + s9.x + a10[0] + p7[0];
}
enum { FA = 6 }; struct T { int bf : __generic(1.0,,, 2, 3, 4,,,); int bg : __generic(1.0,,, FA, 3, 4,,,); };
_Alignas(__generic(1.0,,, 16, 3, 4,,,)) char c20;
_Static_assert(__generic(1.0,,, 16, 0, 0,,,), "zz");
double d21 = __generic(1.0,,, 2.5, 3.5, 4.5,,,);
int a22[] = { __generic(1.0,,, 71, 72, 73,,,), 5 };
int *p23 = __generic(1.0,,, nullptr, 0, 0,,,);
_Bool b24 = __generic(1.0,,, true, 0, 0,,,);
struct S s25 = { .y = __generic(1.0,,, A, 0, 0,,,) };
int v26 = __extension__ __generic(1.0,,, A, 0, 0,,,);
int v27 = (__generic(1.0,,, A, 0, 0,,,));
int v28 = __real__ __generic(1.0,,, A, 0, 0,,,);
