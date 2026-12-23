/* P94 (c): the designator of a function in each site, and the null constants. */
#include <stddef.h>
typedef int F(int x);
int f(int x);
int g(int x);
void take(F *p);
struct S { F *a; F *b; };
F *g_init = f;
F *g_init_addr = &f;
F *g_init_paren = (f);
F *g_init_cast = (F *)f;
F *g_init_deref = &*f;
struct S g_s = {f, &g};
F *g_tab[4] = {f, &g, (f), 0};
struct S g_s0 = {0, NULL};
F *g_null0 = 0;
F *g_nullN = NULL;
F *g_nullptr = nullptr;
F *g_nullvoid = (void *)0;

F *ret_desig(void) { return f; }
F *ret_addr(void) { return &f; }
F *ret_paren(void) { return ((f)); }
F *ret_cast(void) { return (F *)f; }
F *ret_deref(void) { return &*f; }
F *ret_null0(void) { return 0; }
F *ret_nullN(void) { return NULL; }
F *ret_nullptr(void) { return nullptr; }
F *ret_nullvoid(void) { return (void *)0; }

void sites(F *p, int k)
{
    take(f);
    take(&f);
    take((f));
    take((F *)f);
    take(&*f);
    take(0);
    take(NULL);
    take(nullptr);
    take((void *)0);
    F *a1 = f;
    F *a2 = &f;
    F *a3 = (f);
    F *a4 = (F *)f;
    F *a5 = &*f;
    F *a0 = 0;
    F *aN = NULL;
    F *an = nullptr;
    F *av = (void *)0;
    static F *s1 = f;
    static F *s2 = &f;
    static F *s3 = 0;
    static F *s4 = NULL;
    static F *s5 = nullptr;
    static F *s6 = (void *)0;
    static F *s7 = (F *)f;
    struct S l_s = {f, &g};
    struct S l_s0 = {0, NULL};
    F *tab[3] = {f, &g, 0};
    p = f;
    p = &f;
    p = (f);
    p = (F *)f;
    p = 0;
    p = NULL;
    p = nullptr;
    p = (void *)0;
    p = k ? f : g;
    p = k ? &f : &g;
    p = k ? f : 0;
    p = k ? p : &f;
    int c1 = p == f;
    int c2 = f == p;
    int c3 = p == &f;
    int c4 = p != 0;
    int c5 = p == NULL;
    int c6 = p == nullptr;
    int c7 = !p;
    int c8 = p == (void *)0;
    int c9 = p == (F *)f;
    int c10 = p == &*f;
    if (p) {}
    f(1);
    (&f)(1);
    (*f)(1);
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a0; (void)aN; (void)an; (void)av;
    (void)s1; (void)s2; (void)s3; (void)s4; (void)s5; (void)s6; (void)s7; (void)l_s; (void)l_s0; (void)tab;
}
