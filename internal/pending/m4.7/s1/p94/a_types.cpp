// P94 (a), C++20 twin: the same positions, plus an alias-declaration of a function type.
typedef int F(int x);
typedef int (*FP)(int x);
typedef F G;
typedef G *GPT;
using A = int(int x);

struct S
{
    F *m_t;
    int (*m_r)(int x);
    FP m_p;
    G *m_g;
    F **m_tt;
    F *m_arr[2];
    A *m_a;
};

F *g_t;
int (*g_r)(int x);
FP g_p;
G *g_g;
F **g_tt;
F *g_arr_t[2];
int (*g_arr_r[2])(int x);
FP g_arr_p[2];
GPT g_gpt;
A *g_a;

F *res_t();
int (*res_r())(int x);
FP res_p();
G *res_g();
F **res_tt();

void params(F *p_t, int (*p_r)(int x), FP p_p, G *p_g, F **p_tt, F *p_arr_t[], FP p_arr_p[2], A *p_a)
{
    F *l_t = p_t;
    int (*l_r)(int x) = p_r;
    FP l_p = p_p;
    G *l_g = p_g;
    F **l_tt = p_tt;
    F *l_arr_t[2] = {p_t, p_t};
    int (*l_arr_r[2])(int x) = {p_r, p_r};
    static F *s_t;
    static int (*s_r)(int x);
    static FP s_p;
    auto *l_auto = p_t;
    auto l_auto2 = p_t;
    decltype(p_t) l_dt = p_t;
    A *l_a = p_a;
    S s = {p_t, p_r, p_p, p_g, p_tt, {p_t, p_t}, p_a};
    (void)l_t; (void)l_r; (void)l_p; (void)l_g; (void)l_tt; (void)l_arr_t; (void)l_arr_r; (void)s_t; (void)s_r;
    (void)s_p; (void)s; (void)p_arr_t; (void)p_arr_p; (void)l_auto; (void)l_auto2; (void)l_dt; (void)l_a;
}

void twice_same(F *p);
void twice_same(F *p) { (void)p; }
void twice_tr(F *p);
void twice_tr(int (*p)(int x)) { (void)p; }
void twice_rt(int (*p)(int x));
void twice_rt(F *p) { (void)p; }
void twice_pg(FP p);
void twice_pg(G *p) { (void)p; }
void twice_gr(G *p);
void twice_gr(int (*p)(int x)) { (void)p; }
void twice_decls(F *p);
void twice_decls(int (*p)(int x));
void twice_decls(FP p);
F *tres_tr();
int (*tres_tr())(int x) { return 0; }
int (*tres_rt())(int x);
F *tres_rt() { return 0; }

extern F *ext_tr;
extern int (*ext_tr)(int x);
extern int (*ext_rt)(int x);
extern F *ext_rt;
F *ext_tr;
F *ext_rt;
extern F *ext_arr[];
int (*ext_arr[2])(int x);
__typeof__(g_t) g_of;
