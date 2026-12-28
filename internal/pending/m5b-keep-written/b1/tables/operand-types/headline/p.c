#define SAME(e, T) _Static_assert(__builtin_types_compatible_p(__typeof__(e) *, __typeof__(T) *), #e " is " #T)
#define SZ(e, n) _Static_assert(sizeof(e) == n, "sizeof " #e)
struct S { char c[3]; };
void f(int a[4], int b[], int c[static 3], int g(int), const int ci, volatile int vi, struct S s, const char cs[], char mat[2][3], register int r, int (*pa)[4], const int *const cpp) {
    SZ(a, 8); SAME(a, int *);
    SZ(b, 8); SAME(b, int *);
    SZ(c, 8); SAME(c, int *);
    SAME(g, int (*)(int)); SZ(g, 8);
    SAME(ci, const int); SZ(ci, 4);
    SAME(vi, volatile int);
    SAME(s, struct S); SZ(s.c, 3); SZ(s, 3);
    SAME(cs, const char *); SAME(*cs, const char);
    SAME(mat, char (*)[3]); SZ(*mat, 3); SZ(mat[0], 3);
    SAME(r, int); SAME(*pa, int [4]); SZ(*pa, 16);
    SAME(cpp, const int *const);
    _Static_assert(__alignof__(vi) == 4, "al");
}
