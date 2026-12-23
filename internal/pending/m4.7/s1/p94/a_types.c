/* P94 (a): the type of a function pointer in every position, three spellings plus a typedef of a typedef. */
typedef int F(int x);          /* a typedef of a function type */
typedef int (*FP)(int x);      /* a typedef of the pointer */
typedef F G;                   /* a typedef of a typedef */
typedef G *GPT;                /* a typedef of a pointer to a typedef of a typedef */

struct S
{
    F *m_t;
    int (*m_r)(int x);
    FP m_p;
    G *m_g;
    F **m_tt;
    F *m_arr[2];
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

F *res_t(void);
int (*res_r(void))(int x);
FP res_p(void);
G *res_g(void);
F **res_tt(void);

void params(F *p_t, int (*p_r)(int x), FP p_p, G *p_g, F **p_tt, F *p_arr_t[], FP p_arr_p[2])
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
    struct S s = {p_t, p_r, p_p, p_g, p_tt, {p_t, p_t}};
    (void)l_t; (void)l_r; (void)l_p; (void)l_g; (void)l_tt; (void)l_arr_t; (void)l_arr_r; (void)s_t; (void)s_r;
    (void)s_p; (void)s; (void)p_arr_t; (void)p_arr_p;
}

/* a function declared twice: same spelling, then different spellings in both orders */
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
void twice_res_tr(F *p);
F *tres_tr(void);
int (*tres_tr(void))(int x) { return 0; }
int (*tres_rt(void))(int x);
F *tres_rt(void) { return 0; }

/* globals declared twice with different spellings */
extern F *ext_tr;
extern int (*ext_tr)(int x);
extern int (*ext_rt)(int x);
extern F *ext_rt;
F *ext_tr;
F *ext_rt;
extern F *ext_arr[];
int (*ext_arr[2])(int x);

/* does the pointer's type spelled by `typeof` keep the typedef? */
__typeof__(g_t) g_of;
