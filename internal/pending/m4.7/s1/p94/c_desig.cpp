// P94 (c), C++20 twin: the same sites (no (void*)0: it does not convert).
#include <cstddef>
typedef int F(int x);
int f(int x);
int g(int x);
void take(F *p);
struct S { F *a; F *b; };
F *g_init = f;
F *g_init_addr = &f;
F *g_init_paren = (f);
F *g_init_cast = static_cast<F *>(f);
F *g_init_deref = &*f;
S g_s = {f, &g};
F *g_tab[4] = {f, &g, (f), 0};
S g_s0 = {0, NULL};
F *g_null0 = 0;
F *g_nullN = NULL;
F *g_nullptr = nullptr;

F *ret_desig() { return f; }
F *ret_addr() { return &f; }
F *ret_paren() { return ((f)); }
F *ret_cast() { return (F *)f; }
F *ret_deref() { return &*f; }
F *ret_null0() { return 0; }
F *ret_nullN() { return NULL; }
F *ret_nullptr() { return nullptr; }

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
    F *a1 = f;
    F *a2 = &f;
    F *a3 = (f);
    F *a4 = (F *)f;
    F *a5 = &*f;
    F *a0 = 0;
    F *aN = NULL;
    F *an = nullptr;
    static F *s1 = f;
    static F *s2 = &f;
    static F *s3 = 0;
    static F *s4 = NULL;
    static F *s5 = nullptr;
    static F *s7 = (F *)f;
    static F *s8 = static_cast<F *>(f);
    S l_s = {f, &g};
    S l_s0 = {0, NULL};
    F *tab[3] = {f, &g, 0};
    F *br{f};
    F *br2{nullptr};
    p = f;
    p = &f;
    p = (f);
    p = (F *)f;
    p = static_cast<F *>(f);
    p = 0;
    p = NULL;
    p = nullptr;
    p = k ? f : g;
    p = k ? &f : &g;
    p = k ? f : 0;
    p = k ? f : nullptr;
    p = k ? p : &f;
    bool c1 = p == f;
    bool c2 = f == p;
    bool c3 = p == &f;
    bool c4 = p != 0;
    bool c5 = p == NULL;
    bool c6 = p == nullptr;
    bool c7 = !p;
    bool c9 = p == (F *)f;
    bool c10 = p == &*f;
    bool c11 = p == +f;
    if (p) {}
    p = +f;
    f(1);
    (&f)(1);
    (*f)(1);
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a0; (void)aN; (void)an;
    (void)s1; (void)s2; (void)s3; (void)s4; (void)s5; (void)s7; (void)s8; (void)l_s; (void)l_s0; (void)tab; (void)br; (void)br2;
}
